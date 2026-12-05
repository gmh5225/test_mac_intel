from pathlib import Path
from collections import defaultdict
import hashlib,json,os,re,shlex,shutil,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    spec=rd(r/'source.json')
    for tag,node in spec.items():
        raw=r/(tag+'.patch');assert sha(raw)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree'];run('git','-C',base,'apply','--index',raw);assert get('git','-C',base,'write-tree')==node['tree']
    run('cmake','--build',build,'--parallel','4','--target','capstone_static')
    # The controlled driver uses both Capstone entry points and both real iced formatters.
    z=(r/'controlled-driver.cpp').read_text().replace('#include <cstring>','#include <cstring>\n#include <valgrind/callgrind.h>')
    mark='    Result timed=run(reps);';assert z.count(mark)==1;z=z.replace(mark,'    CALLGRIND_ZERO_STATS;\n'+mark+'\n    CALLGRIND_DUMP_STATS_AT("measured decode");')
    (w/'driver.cpp').write_text(z);(w/'control.c').write_text('int measured_route(unsigned long h, int force) { (void)h; (void)force; return 0; }\n')
    run('clang','-O2','-c',w/'control.c','-o',w/'control.o');run('clang++','-std=c++17','-O3','-DNDEBUG','-I',base,'-I',base/'include',w/'driver.cpp',w/'control.o',lib,ice_lib,*flags,'-o',w/'profile')
    core=base/'cs.c';raw=core.read_bytes();c=b'MCInst_InitX86(&mci);';assert raw.count(c)==1;core.write_bytes(raw.replace(c,b'extern unsigned long long full_records; ++full_records; '+c));run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'census.cpp',w/'control.o',lib,'-lm','-o',w/'census')
    from zipfile import ZipFile
    from io import BytesIO
    import struct
    ext=rd(r/'extensions.json');buff=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ext['url']]);assert hashlib.sha256(buff).hexdigest()==ext['package']
    q=ext['modules']['python312.dll']
    with ZipFile(BytesIO(buff)) as archive:member=archive.read('python312.dll')
    assert hashlib.sha256(member).hexdigest()==q['file_sha256'];pe=struct.unpack_from('<I',member,60)[0];n=struct.unpack_from('<H',member,pe+6)[0];beg=pe+24+struct.unpack_from('<H',member,pe+20)[0];ent,=[k for k in range(beg,beg+n*40,40) if member[k:k+8].rstrip(bytes(1))==b'.text']
    size,_,_,at=struct.unpack_from('<IIII',member,ent+8);py=w/'cpython.text';py.write_bytes(member[at:at+size]);assert sha(py)==q['text_sha256'];ix=w/'cpython.tsv';ix.write_text('0 %d %d\n'%(size,q['base']))
    data={'libmvec-amd64':cases['libmvec-amd64/0'],'jpeg-avx2-i386':cases['jpeg-avx2-i386/0'],'cpython-pe32':(0,py,ix,'32')}
    rows={};stats={}
    for key,(_,buf,index,bits) in data.items():
        for mode in (1,2):
            for api in ('private','public'):
                label=key+'/'+str(mode)+'/'+api;lines=get(w/'census',buf,index,str(mode),api,bits).splitlines()
                total=list(map(int,lines[-1].split()));assert len(total)==7 and total[1]>0
                forms={x.split()[1]:int(x.split()[2]) for x in lines[:-1] if x.startswith('form ')}
                prof={x.split()[0]:list(map(int,x.split()[1:])) for x in lines[:-1] if not x.startswith('form ')};assert sum(v[0] for v in prof.values())==total[1]
                rows[label]=dict(summary=total,families=prof,forms=sorted(forms.items(),key=lambda t:-t[1])[:90],bytes_sha256=sha(buf),extents_sha256=sha(index));save('census',rows)
                if api=='public':assert {f:q[0] for f,q in prof.items()}=={f:q[0] for f,q in rows[key+'/'+str(mode)+'/private']['families'].items()}
    for key in ('libmvec-amd64','jpeg-avx2-i386','cpython-pe32'):
        _,buf,index,bits=data[key]
        for mode in ('0','1','2'):
            domain=None
            for api in (('capstone','private','iced') if mode=='0' else ('capstone','private','iced','fast')):
                dump=w/'callgrind';log=w/'valgrind.log';exe=[w/'profile',api,mode,'1',buf,index,bits]
                native=list(map(int,get(*exe).split()))
                val=list(map(int,get('valgrind','--quiet','--tool=callgrind','--instr-atstart=yes','--callgrind-out-file='+str(dump),'--log-file='+str(log),*exe).split()))
                assert len(val)==len(native)==6 and val[2:]==native[2:]
                if domain is None:domain=val[2:5]
                assert domain==val[2:5]
                profile,=[f for f in w.glob('callgrind.*') if f.is_file() and 'measured decode' in f.read_text()[:4000]]
                lines=profile.read_text().splitlines();counts={a.split(':')[0]:int(a.split()[1]) for a in lines if a.startswith(('summary:','totals:'))};summary=counts.get('totals',0);assert summary>0,(counts,lines[:20])
                # A calls= directive attributes the next cost line to a callee.
                # Count only self costs. Compressed names are shared by fn/cfn.
                names={};costs=defaultdict(int);current='';arc=False
                callee='';call_count=0;arcs=defaultdict(lambda:[0,0])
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
                        call_count=int(line.split('=',1)[1].split()[0]);arc=True
                    elif line.startswith(('jump=','jcnd=')):arc=True
                    elif re.match(r'^[0-9*+-]',line):
                        parts=line.split()
                        if not arc and len(parts)>positions:costs[current]+=int(parts[positions])
                        if arc and call_count and len(parts)>positions:
                            slot=arcs[current,callee];slot[0]+=call_count;slot[1]+=int(parts[positions])
                        call_count=0
                        arc=False
                functions=sorted(([n,names.get(f,f).replace(str(w),'<build>')] for f,n in costs.items() if n),reverse=True)
                if sum(n for n,f in functions)!=summary or len(functions)<3:
                    import gzip
                    if not (r.parent/'evidence'/'profile-example.gz').exists():
                        (r.parent/'evidence'/'profile-example.gz').write_bytes(gzip.compress(profile.read_bytes()))
                targets=('strlen','strnlen','memcpy','memmove','cs_regs_access','X86_ATT_appendUnsigned','vsnprintf','SStream_concat')
                by_caller=sorted(([names.get(c,c),names.get(f,f),n,ir] for (f,c),(n,ir) in arcs.items() if any(t in names.get(c,c) for t in targets)), key=lambda a:(a[0],-a[3]))
                # Retain incoming edges to anonymous PLT stubs. Their resolved
                # libc target alone cannot identify the caller responsible.
                layers={};front={c for f,c in arcs if 'strlen' in names.get(c,c)};visited=set()
                for depth in range(4):
                    rows_for_layer=[];next_front=set()
                    for (caller,callee),(calls,cost) in arcs.items():
                        if callee in front:
                            caller_name=names.get(caller,caller);callee_name=names.get(callee,callee)
                            rows_for_layer.append([callee_name,caller_name,calls,cost])
                            if caller_name.startswith('0x') and caller not in visited:next_front.add(caller)
                    if not rows_for_layer:break
                    layers[str(depth)]=sorted(rows_for_layer,key=lambda x:(x[0],-x[3]))
                    visited.update(front);front=next_front
                stats[key+'/'+mode+'/'+api]=dict(strlen_layers=layers,callers=by_caller,guest_instructions=summary,valid=val[2],rejected=val[3],boundaries=val[4],guest_instructions_per_decode=round(summary/(val[2]+val[3]),2),self_attribution=sum(n for n,f in functions),top=functions[:35]);save('profile',stats);dump.unlink();profile.unlink()
    save('complete',dict(complete=True,source=spec,iced=m['iced_revision'],census=len(rows),profiles=len(stats)))


