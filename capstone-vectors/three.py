"""Separate the effect of VEX memory coverage and the four-byte shift of the following PE32 code."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    assert platform.machine()=='aarch64'
    section='.cs_x86_vector_fallback64_text';seen={};proof={};sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    run=lambda *a:sp.run(list(a),check=True);out=lambda *a:sp.check_output(list(a),text=True).strip()
    pr=json.loads((r/'layout-subjects.json').read_bytes());old=pr['stages'];prior=old['base']['commit']
    pad=w/'tail.s'
    pad.write_text('.section '+section+',"ax",%progbits\n.space 4\n.section .note.GNU-stack,"",%progbits\n')
    run('clang','-c',pad,'-o',w/'tail.o')
    def inventory(f):
        with f.open('rb')as inp:
            e=ELFFile(inp);st={}
            for sym in e.get_section_by_name('.symtab').iter_symbols():
                if sym.entry.st_info.type=='STT_FUNC' and isinstance(sym.entry.st_shndx,int) and sym.entry.st_size:
                    sec=e.get_section(sym.entry.st_shndx);st.setdefault(sec.name+'/'+sym.name,[]).append([sym.entry.st_value,sym.entry.st_size])
            for rows in st.values():rows.sort()
            focus={s:[e.get_section_by_name(s)['sh_addr'],e.get_section_by_name(s)['sh_size'],hashlib.sha256(e.get_section_by_name(s).data()).hexdigest()]for s in (section,'.cs_x86_i386_text','.text')}
            return st,focus
    for t in ('base','ifma','memory'):
        if t!='base':
            desc=old[t];p=r/(t+'.patch')
            assert sha(p)==desc['increment_sha256'] and desc['patch_base']==prior
            run('git','-C',base,'apply','--index',p);assert out('git','-C',base,'write-tree')==desc['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            prior=desc['commit']
        if t=='ifma':continue
        prefix='base' if t=='base' else 'wide'
        for padding in ('','pad'):
            k=prefix+padding;f=w/('score-'+k)
            run('clang++',w/'driver.o',lib,ice_lib,*([w/'tail.o'] if padding else []),*flags,'-o',f)
            shutil.copyfile(f,w/('score-'+k+'-copy'))
            st,focus=inventory(f);seen[k]=st;proof[k]=dict(archive=sha(lib),image=sha(f),sections=focus)
        assert proof[prefix]['image']==pr['reference'][t]['executable'] and proof[prefix]['archive']==pr['reference'][t]['archive']
    for k,f in seen.items():
        for name,z in proof['base']['sections'].items():
            if name==section:
                assert proof[k]['sections'][name][0]==z[0]
        proof[k]['changed_functions_from_base']=sum(v!=f.get(s)for s,v in seen['base'].items())
        proof[k]['changed_functions_on_i386']={n:[seen['base'][n],f[n]]for n in seen['base']if n.startswith('.cs_x86_i386_text/') and seen['base'][n]!=f.get(n)}
    for k in ('wide','widepad','basepad'):
        assert proof[k]['sections'][section][1]-proof['base']['sections'][section][1]=={'wide':-4,'widepad':0,'basepad':4}[k]
    assert proof['wide']['changed_functions_on_i386'] and not proof['widepad']['changed_functions_on_i386']
    assert proof['widepad']['sections']['.cs_x86_i386_text']==proof['base']['sections']['.cs_x86_i386_text']
    save('images',proof)
    target=FixedProgram(w,'score',save);os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    tags=[tag+suffix for tag in proof for suffix in ('','-copy')];times={}
    for case in ('putty-32-0.85/1','putty-32-0.85/2','libssl3t64-i386/1','openssl-ifma/1','openssl-ifma/2'):
        mode,raw,idx,bits=cases[case]
        def visit(tag,n):return list(map(int,out('setarch','aarch64','-R',target.select(tag),'private',str(mode),str(n),raw,idx,bits).split()))
        once={tag:visit(tag,1)for tag in tags};assert len({tuple(v[2:])for v in once.values()})==1
        reps=max(1,math.ceil(12e6/min(x[0] for x in once.values())));goal=visit('base',reps)[2:];bands=[]
        rng=random.Random('isolated four-byte input-section extent '+case)
        for index in range(29):
            rng.shuffle(tags);row={}
            for tag in tags+tags[::-1]:
                v=visit(tag,reps);assert v[2:]==goal and min(v[:2])>0
                sums=row.setdefault(tag,[0,0]);sums[0]+=v[0];sums[1]+=v[1]
            bands.append(row)
        times[case]=dict(rows=bands,reps=reps,expected=goal,one=once['base'][2:]);save('timings',times)
    save('complete',dict(complete=True,source=pr,isa=platform.machine(),cases=list(times)))

