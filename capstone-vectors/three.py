from collections import Counter
from pathlib import Path
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from public_clients import link
import hashlib,io,json,re,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
    def get(*args):return sp.check_output(args,text=True).strip()
    def run(*args):sp.run(args,check=True)
    spec=rd(r/'source.json');fixtures={};control={};profiles={};images={}
    for q in rd(r/'training.json'):
        arch=q['arch'];package=w/(arch+'.deb')
        run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',package)
        assert sha(package.read_bytes())==q['package_sha256']==rd(r/'previous-inputs.json')[arch]['package']
        raw=deb_binary(package,'ls');sec=ELFFile(io.BytesIO(raw)).get_section_by_name('.text')
        ref=rd(r/'previous-inputs.json')[arch];assert sha(raw)==ref['binary'] and sha(sec.data())==ref['text']
        path=w/(arch+'.text');path.write_bytes(sec.data());fixtures[arch]=('aarch64' if arch=='arm64' else arch,path,str(sec['sh_addr']));package.unlink()
    assert set(fixtures)=={'riscv64','arm','arm64','mips64el','ppc64el'}
    expected=rd(r/'known-images.json')
    for tag,node in spec.items():
        assert get('git','-C',base,'write-tree')==node['from_tree']
        if node['sha256']!=sha(b''):
            f=r/(tag+'.patch');assert sha(f.read_bytes())==node['sha256'];run('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==node['tree']
        link(r,w,base,lib,flags,tag,save);exe=w/('api-'+tag)
        images[tag]=dict(archive=sha(lib.read_bytes()),api=sha(exe.read_bytes()))
        assert all(images[tag][k]==v for k,v in expected[tag].items()),(tag,images[tag],expected[tag])
        for arch,(label,path,addr) in fixtures.items():
            for mode in ('0','1','2'):
                key=arch+'/'+mode;cmd=[exe,label,path,mode,'1',addr];native=list(map(int,get(*cmd).split()))
                file=w/'callgrind';val=list(map(int,get('valgrind','--quiet','--tool=callgrind','--collect-atstart=no','--toggle-collect=cs_disasm_iter','--toggle-collect=cs_regs_access','--callgrind-out-file='+str(file),*cmd).split()))
                assert native[2:]==val[2:]==control.setdefault(key,val[2:]) and min(val[:3])>0
                names={};cost=Counter();func='';edge=False;positions=1;lines=file.read_text().splitlines()
                for line in lines:
                    if line.startswith('positions:'):positions=len(line.split())-1
                    elif line.startswith(('fn=','cfn=')):
                        name=line.split('=',1)[1];v=re.fullmatch(r'\((\d+)\)(?: (.+))?',name)
                        if v:
                            name=v[1]
                            if v[2]:names[name]=v[2]
                        if line.startswith('fn='):func=name
                    elif line.startswith(('calls=','jump=','jcnd=')):edge=True
                    elif re.match(r'^[0-9*+-]',line):
                        parts=line.split()
                        if not edge and len(parts)>positions:cost[func]+=int(parts[positions])
                        edge=False
                total=int(next(s.split()[1] for s in lines if s.startswith('totals:')))
                by_fn=Counter()
                for n,count in cost.items():
                    if count:by_fn[names.get(n,n)]+=count
                assert sum(by_fn.values())==total and by_fn['cs_disasm_iter']>0 and (mode!='2' or by_fn['cs_regs_access']>0),(key,total,by_fn.most_common(8))
                profiles[key+'/'+tag]=dict(guest=total,per_record=total/(val[2]+val[3]),self=dict(by_fn));save('profile',profiles);file.unlink()
    save('complete',dict(complete=True,source=spec,images=images,profiles=len(profiles),domains=control))

