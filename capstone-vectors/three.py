from collections import Counter
from pathlib import Path
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from public_clients import link
import bisect,os,hashlib,io,json,re,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
    def get(*args):return sp.check_output(args,text=True).strip()
    def run(*args):sp.run(args,check=True)
    spec=rd(r/'source.json');fixtures={};control={};profiles={};images={}
    oracle=rd(r/'riscv-mode-inputs.json');q,=[q for q in rd(r/'training.json') if q['arch']=='riscv64'];package=w/'riscv.deb'
    run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',package);assert sha(package.read_bytes())==q['package_sha256']
    for name in ('ls','cat','cp'):
        key='riscv64-'+name;raw=deb_binary(package,name);sec=ELFFile(io.BytesIO(raw)).get_section_by_name('.text')
        assert sha(raw)==oracle[key]['binary'] and sha(sec.data())==oracle[key]['text'] and sec['sh_addr']==oracle[key]['address']
        path=w/(name+'.text');path.write_bytes(sec.data());fixtures[key]=('riscv64',path,str(sec['sh_addr']))
    package.unlink();run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'riscv-options.cpp','-o',w/'rv.o')
    run('clang','-O2','-fno-builtin-memset','-I',base/'include','-c',r/'clear.c','-o',w/'clear.o');clears={};edges={}
    for tag,node in spec.items():
        assert get('git','-C',base,'write-tree')==node['from_tree']
        if node['sha256']!=sha(b''):
            f=r/(tag+'.patch');assert sha(f.read_bytes())==node['sha256'];run('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==node['tree']
        exe=w/('options-'+tag);run('clang++',w/'rv.o',lib,*flags,'-o',exe);images[tag]=dict(archive=sha(lib.read_bytes()),api=sha(exe.read_bytes()))
        hi=w/('addresses-'+tag);run('clang++','-no-pie',w/'rv.o',w/'clear.o',lib,*flags,'-Wl,--wrap=memset','-Wl,--wrap=cs_disasm_iter','-o',hi)
        funcs=sorted((int(v[0],16),v[2]) for line in get('nm','-n','--defined-only',hi).splitlines() if len(v:=line.split(None,2))==3 and v[1] in ('T','t'))
        starts=[t[0] for t in funcs]
        for arch,(label,path,addr) in fixtures.items():
            for mode in ('1','2','6'):
                key=arch+'/'+mode;cmd=[exe,label,path,mode,'1',addr];native=list(map(int,get(*cmd).split()))
                file=w/'callgrind';val=list(map(int,get('valgrind','--quiet','--tool=callgrind','--collect-atstart=no','--toggle-collect=cs_disasm_iter','--toggle-collect=cs_regs_access','--callgrind-out-file='+str(file),*cmd).split()))
                assert native[2:]==val[2:]==control.setdefault(key,val[2:]) and min(val[:3])>0
                count_file=w/'zero.tsv';probe=list(map(int,sp.check_output([hi,*cmd[1:]],env=dict(os.environ,RV_CLEAR_COUNTS=str(count_file)),text=True).split()));assert probe[2:]==val[2:]
                histogram={}
                for row in count_file.read_text().splitlines():
                    pc,n,align,count=row.split();at=int(pc,16);pos=bisect.bisect_right(starts,at)-1;fn=funcs[pos];site=fn[1]+'+'+hex(at-fn[0]);histogram.setdefault(site+'/'+n,{})[align]=int(count)
                assert histogram;clears[key+'/'+tag]=histogram;save('clear-addresses',clears)
                names={};cost=Counter();incoming=Counter();invoke=Counter();func=callee='';edge=False;call_count=0;positions=1;lines=file.read_text().splitlines()
                for line in lines:
                    if line.startswith('positions:'):positions=len(line.split())-1
                    elif line.startswith(('fn=','cfn=')):
                        name=line.split('=',1)[1];v=re.fullmatch(r'\((\d+)\)(?: (.+))?',name)
                        if v:
                            name=v[1]
                            if v[2]:names[name]=v[2]
                        if line.startswith('fn='):func=name
                        else:callee=name
                    elif line.startswith(('calls=','jump=','jcnd=')):
                        edge=True;call_count=int(line.split('=',1)[1].split()[0]) if line.startswith('calls=') else 0
                    elif re.match(r'^[0-9*+-]',line):
                        parts=line.split()
                        if edge and call_count and len(parts)>positions:
                            incoming[func,callee]+=int(line.split()[positions]);invoke[func,callee]+=call_count
                        if not edge and len(parts)>positions:cost[func]+=int(parts[positions])
                        edge=False
                total=int(next(s.split()[1] for s in lines if s.startswith('totals:')))
                by_fn=Counter()
                for n,count in cost.items():
                    if count:by_fn[names.get(n,n)]+=count
                assert sum(by_fn.values())==total and by_fn['cs_disasm_iter']>0 and (mode!='2' or by_fn['cs_regs_access']>0),(key,total,by_fn.most_common(8))
                tallies={}
                for (src,dest),ticks in incoming.items():
                    if 'memset' in names.get(dest,dest):tallies[names.get(src,src)+' -> '+names.get(dest,dest)]=dict(calls=invoke[src,dest],guest=ticks)
                assert tallies,(key,by_fn.most_common(12));edges[key+'/'+tag]=tallies;save('clear-edges',edges)
                profiles[key+'/'+tag]=dict(guest=total,per_record=total/(val[2]+val[3]),self=dict(by_fn));save('profile',profiles);file.unlink()
    save('complete',dict(complete=True,source=spec,images=images,profiles=len(profiles),domains=control))

