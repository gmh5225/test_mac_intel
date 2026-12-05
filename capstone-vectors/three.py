from pathlib import Path
import hashlib,json,math,os,platform,random,shlex,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*a,**kw):sp.run(a,check=True,**kw)
    def get(*a):return sp.check_output(a,text=True).strip()
    spec=rd(r/'source.json');known=rd(r/'known-images.json');img={};counts={};verified={}
    names=('putty-32-0.85','cpython-pe32','libssl3t64-i386','jpeg-avx2-i386','libmvec-amd64','putty-64-0.85')
    data={k:cases[k+'/0'] for k in names if k+'/0' in cases}
    if 'cpython-pe32' not in data:
        import io,struct,zipfile
        ref=rd(r/'extensions.json');raw=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url']]);assert hashlib.sha256(raw).hexdigest()==ref['package']
        q=ref['modules']['python312.dll']
        with zipfile.ZipFile(io.BytesIO(raw)) as zp:member=zp.read('python312.dll')
        assert hashlib.sha256(member).hexdigest()==q['file_sha256'];pe=struct.unpack_from('<I',member,60)[0];n=struct.unpack_from('<H',member,pe+6)[0];beg=pe+24+struct.unpack_from('<H',member,pe+20)[0];ent,=[k for k in range(beg,beg+n*40,40) if member[k:k+8].rstrip(bytes(1))==b'.text'];size,_,_,at=struct.unpack_from('<IIII',member,ent+8);f=w/'whole-python312.text';f.write_bytes(member[at:at+size]);assert sha(f)==q['text_sha256'] and size==q['bytes'];ix=w/'whole-python312.tsv';ix.write_text('0 %d %d'%(size,q['base'])+chr(10));assert ix.read_bytes().splitlines()==[b'0 %d %d'%(size,q['base'])];data['cpython-pe32']=(0,f,ix,'32')
    assert set(data)==set(names),data.keys()
    adapter=w/'gas-adapter';adapter.mkdir();iced_src=r.parent/'iced-source'
    assert get('git','-C',iced_src,'rev-parse','HEAD')==m['iced_revision']
    cargo=(r/'Cargo.toml').read_text().replace('ICED_ROOT',str(iced_src));assert cargo.count('"intel"')==1;cargo=cargo.replace('"intel"','"gas"')
    source=(r/'iced.rs').read_text();assert source.count('IntelFormatter')==3;source=source.replace('IntelFormatter','GasFormatter')
    source+=(r/'gas-smoke.rs').read_text();(adapter/'Cargo.toml').write_text(cargo);(adapter/'iced.rs').write_text(source);shutil.copyfile(r/'Cargo.lock',adapter/'Cargo.lock')
    smoke=sp.check_output(['cargo','test','--release','--locked','--lib','--','--nocapture'],cwd=adapter,text=True)
    assert 'gas_example=add' in smoke and '1 passed' in smoke,smoke
    run('cargo','build','--locked','--release',cwd=adapter);gas=adapter/'target/release/libiced_compare.a'
    save('gas',dict(iced=m['iced_revision'],rust=get('rustc','--version'),adapter=sha(adapter/'iced.rs'),features=cargo.split('features=[')[-1].split(']')[0],sample=[s for s in smoke.splitlines() if 'gas_example=' in s],library=sha(gas)))
    def instrument(name):
        s=(r/name).read_text();line='    Result timed=run(reps);';assert s.count(line)==1
        s='#include <valgrind/callgrind.h>'+chr(10)+s.replace(line,'    CALLGRIND_ZERO_STATS;'+chr(10)+line+chr(10)+'    CALLGRIND_DUMP_STATS_AT("measured decode");')
        src=w/name;src.write_text(s);return src
    frozen=w/'iced-only';run('clang++','-O3','-DNDEBUG','-std=c++17',instrument('gas-only.cpp'),gas,*flags,'-o',frozen)
    frozen.chmod(0o555);before=sha(frozen)
    assert 'cs_disasm_iter' not in get('nm','--defined-only',frozen)
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',instrument('att-driver.cpp'),'-o',w/'driver.o')
    programs={'iced':(frozen,'iced')}
    for tag,node in spec.items():
        raw=r/(tag+'.patch');assert sha(raw)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',raw);assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        target=w/('cap-'+tag);run('clang++',w/'driver.o',lib,gas,*flags,'-o',target);programs[tag]=(target,'capstone')
    from collections import defaultdict
    import re
    stats={};domains={};engine_values={}
    for tag,(target,engine) in programs.items():
        for key in ('putty-32-0.85','jpeg-avx2-i386','libmvec-amd64'):
            _,buf,index,bits=data[key]
            for mode in ('0','1','2'):
                dump=w/'callgrind';log=w/'valgrind.log';exe=[target,engine,mode,'1',buf,index,bits]
                native=list(map(int,get(*exe).split()))
                val=list(map(int,get('valgrind','--quiet','--tool=callgrind','--instr-atstart=yes','--callgrind-out-file='+str(dump),'--log-file='+str(log),*exe).split()))
                assert len(val)==len(native)==6 and val[2:]==native[2:]
                domain=val[2:5];assert domains.setdefault(key,domain)==domain
                k=key+'/'+mode+'/'+engine;assert engine_values.setdefault(k,val[5])==val[5]
                profile,=[f for f in w.glob('callgrind.*') if f.is_file() and 'measured decode' in f.read_text()[:4000]]
                lines=profile.read_text().splitlines();counts={a.split(':')[0]:int(a.split()[1]) for a in lines if a.startswith(('summary:','totals:'))};summary=counts.get('totals',0);assert summary>0,(counts,lines[:20])
                # A calls= directive attributes the next cost line to a callee.
                # Count only self costs. Compressed names are shared by fn/cfn.
                names={};costs=defaultdict(int);current='';arc=False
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
                stats[key+'/'+mode+'/'+tag]=dict(guest_instructions=summary,valid=val[2],rejected=val[3],boundaries=val[4],guest_instructions_per_decode=round(summary/(val[2]+val[3]),2),self_attribution=sum(n for n,f in functions),top=functions);save('profile',stats);dump.unlink();profile.unlink()
    assert sha(frozen)==before
    save('complete',dict(complete=True,source=spec,profiles=len(stats),domains=domains,immutable_iced=before,iced_library=sha(gas),isa=platform.machine()))
