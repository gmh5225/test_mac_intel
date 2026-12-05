from pathlib import Path
from collections import defaultdict
import hashlib,json,os,re,shlex,shutil,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    spec=rd(r/'source.json')
    from zipfile import ZipFile
    from io import BytesIO
    import struct
    ext=rd(r/'extensions.json');buff=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ext['url']]);assert hashlib.sha256(buff).hexdigest()==ext['package']
    q=ext['modules']['python312.dll']
    with ZipFile(BytesIO(buff)) as archive:member=archive.read('python312.dll')
    assert hashlib.sha256(member).hexdigest()==q['file_sha256'];pe=struct.unpack_from('<I',member,60)[0];n=struct.unpack_from('<H',member,pe+6)[0];beg=pe+24+struct.unpack_from('<H',member,pe+20)[0];ent,=[k for k in range(beg,beg+n*40,40) if member[k:k+8].rstrip(bytes(1))==b'.text']
    size,_,_,at=struct.unpack_from('<IIII',member,ent+8);py=w/'cpython.text';py.write_bytes(member[at:at+size]);assert sha(py)==q['text_sha256'];ix=w/'cpython.tsv';ix.write_text('0 %d %d\n'%(size,q['base']))
    data={'putty-32-0.85':cases['putty-32-0.85/0'],'libmvec-amd64':cases['libmvec-amd64/0'],'jpeg-avx2-i386':cases['jpeg-avx2-i386/0'],'cpython-pe32':(0,py,ix,'32')}
    stats={};domains={};api='capstone'
    for tag,node in spec.items():
        raw=r/(tag+'.patch');assert sha(raw)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree'];run('git','-C',base,'apply','--index',raw);assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        z=(r/'att-driver.cpp').read_text().replace('#include <cstring>','#include <cstring>\n#include <valgrind/callgrind.h>')
        mark='    Result timed=run(reps);';assert z.count(mark)==1;z=z.replace(mark,'    CALLGRIND_ZERO_STATS;\n'+mark+'\n    CALLGRIND_DUMP_STATS_AT("measured decode");')
        (w/'driver.cpp').write_text(z);(w/'control.c').write_text('int measured_route(unsigned long h, int force) { (void)h; (void)force; return 0; }\n')
        run('clang','-O2','-c',w/'control.c','-o',w/'control.o');run('clang++','-std=c++17','-O3','-DNDEBUG','-I',base,'-I',base/'include',w/'driver.cpp',w/'control.o',lib,ice_lib,*flags,'-o',w/'profile')
        so=w/(tag+'.so')
        run('clang','-shared','-Wl,-Bsymbolic','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
        if tag=='base':
            for stem in ('callback','probe'):run('clang++','-std=c++17','-O2','-I',base/'include',r/(stem+'.cpp'),'-ldl','-o',w/stem)
        else:
            traces=json.loads(get(w/'callback',w/'base.so',so));events=[get(w/'probe',so,k) for k in ('0','1')]
            assert traces['cases']==396 and traces['callbacks']==542 and events==['72 16912957999018613280','72 17942047521018991392'],(traces,events)
            save('callbacks-'+tag,dict(traces=traces,events=events))
        for key,(_,buf,index,bits) in data.items():
            for mode in ('1','2'):
                dump=w/'callgrind';log=w/'valgrind.log';exe=[w/'profile',api,mode,'1',buf,index,bits]
                native=list(map(int,get(*exe).split()))
                val=list(map(int,get('valgrind','--quiet','--tool=callgrind','--instr-atstart=yes','--callgrind-out-file='+str(dump),'--log-file='+str(log),*exe).split()))
                assert len(val)==len(native)==6 and val[2:]==native[2:]
                key_mode=key+'/'+mode
                if key_mode not in domains:domains[key_mode]=val[2:]
                assert domains[key_mode]==val[2:]
                profile,=[f for f in w.glob('callgrind.*') if f.is_file() and 'measured decode' in f.read_text()[:4000]]
                lines=profile.read_text().splitlines();counts={a.split(':')[0]:int(a.split()[1]) for a in lines if a.startswith(('summary:','totals:'))};summary=counts.get('totals',0);assert summary>0,(counts,lines[:20])
                # A calls= directive attributes the next cost line to a callee.
                # Count only self costs. Compressed names are shared by fn/cfn.
                names={};costs=defaultdict(int);edges=defaultdict(int);callee='';current='';arc=False
                positions=1
                for line in lines:
                    if line.startswith('positions:'):positions=len(line.split())-1
                    if line.startswith(('fn=','cfn=')):
                        name=line.split('=',1)[1]
                        match=re.fullmatch(r'\((\d+)\)(?: (.+))?',name)
                        if match:
                            name=match[1]
                            if match[2]:names[name]=match[2]
                        if line.startswith('fn='):current=name
                        else:callee=name
                    elif line.startswith('calls='):
                        edges[callee]+=int(line.split('=',1)[1].split()[0]);arc=True
                    elif line.startswith(('calls=','jump=','jcnd=')):arc=True
                    elif re.match(r'^[0-9*+-]',line):
                        parts=line.split()
                        if not arc and len(parts)>positions:costs[current]+=int(parts[positions])
                        arc=False
                functions=sorted(([n,names.get(f,f).replace(str(w),'<build>')] for f,n in costs.items() if n),reverse=True)
                if sum(n for n,f in functions)!=summary or len(functions)<3:
                    import gzip
                    if not (r.parent/'evidence'/'profile-example.gz').exists():
                        (r.parent/'evidence'/'profile-example.gz').write_bytes(gzip.compress(profile.read_bytes()))
                calls=defaultdict(int)
                watch={'SStream_concat','vsnprintf','__vsnprintf_internal','__printf_buffer','_itoa_word','printUnsignedNumber','X86_get_op_access','X86_ATT_appendRegister'}
                for f,n in edges.items():
                    name=names.get(f,f)
                    if name in watch:calls[name]+=n
                assert calls['SStream_concat']>0 and (tag!='records' or calls['printUnsignedNumber']>0),(tag,key,mode,calls)
                stats[key+'/'+mode+'/'+tag]=dict(calls=dict(calls),guest_instructions=summary,valid=val[2],rejected=val[3],boundaries=val[4],guest_instructions_per_decode=round(summary/(val[2]+val[3]),2),self_attribution=sum(n for n,f in functions),top=functions[:35]);save('profile',stats);dump.unlink();profile.unlink()
    save('complete',dict(complete=True,source=spec,profiles=len(stats),domains=domains))
