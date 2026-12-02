from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from profile_corpus import deb_binary

def get(*a):return sp.check_output(a,text=True).strip()
def digest(b):return hashlib.sha256(b).hexdigest()
def identity(p):
    with p.open('rb') as f:
        elf=ELFFile(f)
        sections={s.name:[s['sh_addr'],s['sh_size'],digest(s.data())] for s in elf.iter_sections() if s['sh_flags']&4 and s['sh_size']}
        wanted={'cs_disasm_iter','X86_disasmIterText','X86_disasmIter32','X86_disasmIterCanonical','X86_disasmIter'}
        symbols={x.name:[x['st_value'],x['st_size'],x['st_info']['bind']] for x in elf.get_section_by_name('.symtab').iter_symbols() if x.name in wanted and x['st_size']}
    return dict(sections=sections,symbols=symbols)
def group(r,w,src,build,lib,ice_lib,flags,save,m,cases):
    from public_clients import link
    from domain import measure as domain
    sources=json.loads((r/'linked-source.json').read_bytes())
    stages=tuple(sources);arch=platform.machine();pictures={}
    get('clang++','-O3','-DNDEBUG','-std=c++17','-I',src,'-I',src/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for stage in stages:
        if stage!='base':
            get('git','-C',src,'read-tree','--reset','-u',sources['base']['tree'])
            patch=r/(stage+'.patch');assert digest(patch.read_bytes())==sources[stage]['sha256']
            get('git','-C',src,'apply','--index',patch)
            sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        assert get('git','-C',src,'write-tree')==sources[stage]['tree']
        for stem,obj in [('score','driver.o'),('att','att.o')]:get('clang++',w/obj,lib,ice_lib,*flags,'-o',w/(stem+'-'+stage))
        get('clang++','-O3','-std=c++17','-I',src/'include',r/'split-timing.cpp',lib,*flags,'-o',w/('foreign-'+stage))
        link(r,w,src,lib,flags,stage,save)
        domain(r,w,src,build,lib,stage,cases,lambda n,v:save(n+'-'+stage,v))
        for stem in ('score','att','api','foreign'):
            p=w/(stem+'-'+stage);shutil.copyfile(p,w/(stem+'-'+stage+'-copy'))
            pictures.setdefault(stage,{})[stem]=identity(p)
            if stage!='base':
                sy=pictures[stage][stem]['symbols']
                assert 'X86_disasmIterCanonical' in sy
                target=sy['cs_disasm_iter']
                assert target[0]==(sy['X86_disasmIterCanonical'][0] if target[2]=='STB_WEAK' else sy['X86_disasmIterText'][0] if stage=='alias' else pictures[stage][stem]['sections']['.cs_x86_public_entry'][0]),(stem,stage,sy)
                if stem in ('score','att'):assert target[2]=='STB_GLOBAL',(stem,stage,sy)
        if stage=='base':assert digest((w/'runner').read_bytes())==digest((w/'score-base').read_bytes())
    save('images',pictures)
    sel={s:FixedProgram(w,s,save) for s in ('score','att','api','foreign')}
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    times={}
    def run(stem,key,engines,params):
        tags=[(s+c,e) for s in stages for c in ('','-copy') for e in engines]
        def visit(t,n):return list(map(int,get('setarch',arch,'-R',sel[stem].select(t[0]),*params(t[1],n)).split()))
        once={t:visit(t,1) for t in tags};n=max(1,math.ceil(6e6/min(x[0] for x in once.values())))
        truth={e:visit(('base',e),n)[2:] for e in engines}
        assert all(v[2:]==once['base',t[1]][2:] for t,v in once.items())
        blocks=[];rng=random.Random('natural linked complete iterator '+stem+key+arch+platform.node())
        for _ in range(13):
            rng.shuffle(tags);block={}
            for t in tags+tags[::-1]:
                values=visit(t,n)
                assert values[2:]==truth[t[1]] and min(values[:2])>0,(stem,key,t)
                row=block.setdefault('/'.join(t),[0,0]);row[0]+=values[0];row[1]+=values[1]
            blocks.append(block)
        times[stem+'/'+key]=dict(records=next(iter(once.values()))[2],reps=n,checks=truth,blocks=blocks)
        save('timings',times)
    for label in ('putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libmvec-amd64','openssl-ifma','libssl3t64-i386'):
        for mode in (0,1,2):
            _,raw,idx,bits=cases[label+'/'+str(mode)]
            args=lambda e,n:[e,str(mode),str(n),raw,idx,bits]
            engines=('capstone','private','iced') if not mode else ('capstone','private','fast')
            run('score',label+'/'+str(mode),engines,args)
            if mode and label in ('putty-32-0.85','libmvec-amd64','openssl-ifma'):run('att',label+'/'+str(mode),('capstone','private'),args)
            if label in ('putty-32-0.85','jpeg-avx2-i386','libmvec-amd64'):
                addr,={int(line.split()[2])-int(line.split()[0]) for line in idx.read_text().splitlines()}
                run('api',label+'/'+str(mode),('capstone',),lambda e,n:['i386' if bits=='32' else 'amd64',raw,str(mode),str(n),str(addr)])
    for item in json.loads((r/'training.json').read_bytes()):
        guest=item['arch'];package=w/(guest+'.deb')
        get('curl','-fsSL','--retry','3','--max-time','90',item['url'],'-o',package)
        assert digest(package.read_bytes())==item['package_sha256']
        elf=ELFFile(io.BytesIO(deb_binary(package,'ls')));sect=elf.get_section_by_name('.text')
        raw=w/(guest+'.text');raw.write_bytes(sect.data());package.unlink()
        for mode in (0,1,2):
            run('foreign',guest+'/'+str(mode),('capstone',),lambda e,n:['aarch64' if guest=='arm64' else guest,raw,str(mode),str(n),str(sect['sh_addr'])])
    blob=b'\x90\x40\x48\x89\xd8\x83\xc0\x01\x50\x58\xc3'*128
    raw=w/'scalar16.bin';idx=w/'scalar16.tsv';raw.write_bytes(blob);idx.write_text(f'0 {len(blob)} 32768\n')
    for mode in (0,1,2):run('score','scalar16/'+str(mode),('capstone','private'),lambda e,n:[e,str(mode),str(n),raw,idx,'16'])
    if arch=='x86_64':
        from firmware import prepare
        raw,idx,receipt=prepare(w)
        save('firmware',receipt)
        for mode in (0,1,2):run('score','seabios16/'+str(mode),('capstone','private'),lambda e,n:[e,str(mode),str(n),raw,idx,'16'])
    save('complete',dict(complete=True,isa=arch,source=sources,rows=len(times),firmware=arch=='x86_64'))

