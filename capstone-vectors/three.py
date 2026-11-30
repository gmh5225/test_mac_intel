"""Compare matching decoder and formatter images with a common executable inode and two independent labels."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    get=lambda *a:sp.check_output(a,text=True).strip()
    stages=('base', 'sectioned', 'natural')
    objects={};images={};previous=m['base_commit'];reports={}
    for stage in stages:
        if stage!='base':
            descriptor=json.loads((r/(stage+'.json')).read_bytes())
            patch=r/(stage+'.patch')
            assert sha(patch)==descriptor.get('increment_sha256',descriptor['sha256']) and descriptor.get('patch_base',descriptor['parent'])==previous
            get('git','-C',base,'apply','--index',patch)
            assert get('git','-C',base,'write-tree')==descriptor['tree']
            previous=descriptor['commit'];sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
            sp.run(['clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/('score-'+stage)],check=True)
        else:shutil.copyfile(w/'runner',w/'score-base')
        if stage=='base':
            sp.run(['clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o'],check=True)
        att=w/('att-'+stage)
        sp.run(['clang++',w/'att.o',lib,ice_lib,*flags,'-o',att],check=True)
        shutil.copyfile(att,w/('att-'+stage+'-copy'))
        foreign=w/('foreign-'+stage)
        sp.run(['clang++','-O3','-std=c++17','-I',base/'include',r/'split-timing.cpp',lib,*flags,'-o',foreign],check=True)
        shutil.copyfile(foreign,w/('foreign-'+stage+'-copy'))
        exe=w/('score-'+stage);exe.chmod(0o755);shutil.copyfile(exe,w/('score-'+stage+'-copy'))
        if stage=='base':
            sp.run(['clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include',r/'reference.cpp',lib,ice_lib,*flags,'-o',w/'reference'],check=True)
        names=get('ar','t',lib).splitlines();assert len(names)==len(set(names))
        objects[stage]={k:hashlib.sha256(sp.check_output(['ar','p',lib,k])).hexdigest() for k in names}
        images[stage]=dict(commit=previous,archive=sha(lib),executable=sha(exe))
        from elftools.elf.elffile import ELFFile
        with exe.open('rb')as f:
            el=ELFFile(f)
            names={'X86_disasmIterText','X86_disasmIter32','X86_decodeOutputMiss32','X86_decodeOutputMiss64','X86_writeVexRegisterImmediate','X86_decodeVexOutputMiss64','cs_disasm_iter','cs_decode_full_insn','X86_getInstruction','X86_ATT_printInst','printInstruction'}
            positions={}
            sections={sec.name:[sec['sh_addr'],sec['sh_size'],sec['sh_addralign']] for sec in el.iter_sections() if sec['sh_flags']&4 and sec['sh_size']}
            all_functions={}
            for sym in el.get_section_by_name('.symtab').iter_symbols():
                if not isinstance(sym.entry.st_shndx,int) or sym.entry.st_info.type!='STT_FUNC' or not sym.entry.st_size:continue
                sec=el.get_section(sym.entry.st_shndx);key=sec.name+'/'+sym.name
                all_functions.setdefault(key,[]).append([sym.entry.st_value,sym.entry.st_size])
            for key,v in all_functions.items():v.sort()
            save('layout-'+stage,dict(sections=sections,functions=all_functions))
            names.update(('decodeEVEXRegisters64','decodeEVEXInstruction','decodeInstructionScan','decodeInstructionFull','X86_decodeRegisterFallback32','X86_disasmIter','X86_scanBatch'))
            for z in el.get_section_by_name('.symtab').iter_symbols():
                if z.name in names and z.entry.st_size and isinstance(z.entry.st_shndx,int):
                    sec=el.get_section(z.entry.st_shndx);start=z.entry.st_value-sec['sh_addr'];raw=sec.data()[start:start+z.entry.st_size]
                    positions[z.name]=[z.entry.st_value,z.entry.st_size,hashlib.sha256(raw).hexdigest()]
            assert {'X86_disasmIter32','X86_decodeOutputMiss32','cs_disasm_iter'}<=positions.keys() and 'decodeEVEXRegisters64' not in positions
            images[stage]['functions']=positions
        spans={}
        for k,(mode,raw,idx,bits)in cases.items():
            if mode:continue
            audit=get(exe,'audit','0','1',raw,idx,bits);rows=[list(map(int,l.split()))for l in audit.splitlines()]
            assert all(z[3]==z[4] and z[1]==z[5]for z in rows)
            spans[k]=[hashlib.sha256(audit.encode()).hexdigest(),len(rows),sum(z[4]for z in rows)]
        assert not reports or reports['base']==spans;reports[stage]=spans
    oracle=json.loads((r/'base-images.json').read_bytes())[platform.machine()]
    assert images['base']['archive']==oracle['archive'] and images['base']['executable']==oracle['score_program'] and objects['base']==oracle['objects']
    diff={}
    for a,b in zip(stages,stages[1:]):
        x,y=objects[a],objects[b];delta={name for name in x.keys()|y.keys() if x.get(name)!=y.get(name)}
        expected={'X86VectorOutput.c.o'}
        assert delta==(expected if platform.machine()=='x86_64' else set()),(b,delta)
        assert bool(delta)==(images[a]['archive']!=images[b]['archive'])==(images[a]['executable']!=images[b]['executable'])
        diff[a+'/'+b]=sorted(delta)
    save('images',dict(stages=images,objects=objects,deltas=diff,spans=reports))
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    prior=json.loads((r/'prior.json').read_bytes())
    for stage in stages:
        assert all(images[stage][k]==v for k,v in prior[stage].items()),(stage,images[stage],prior[stage])
    selected=['jpeg-avx2-i386/1','jpeg-avx2-i386/2','openssl-expanded/1','openssl-expanded/2','openssl-ifma/1','openssl-ifma/2','putty-32-0.85/1','putty-complete/0']
    target=FixedProgram(w,'score',save);affinity=['setarch',platform.machine(),'-R'];cycles={}
    for key in selected:
        mode,raw,index,bits=cases[key]
        engines=('private','fast') if mode else ('private','iced')
        tags=[(st,eng,copy)for st in stages for eng in engines for copy in ('','-copy')]
        def visit(tag,n):
            st,eng,copy=tag
            return list(map(int,get(*affinity,target.select(st+copy),eng,str(mode),str(n),raw,index,bits).split()))
        once={t:visit(t,1)for t in tags};assert len({tuple(v[2:5])for v in once.values()})==1
        reps=max(1,math.ceil(8000000/min(v[0]for v in once.values())))
        checks={t:visit(t,reps)[2:]for t in tags}
        assert all(v==checks['base',t[1],'']for t,v in checks.items())
        seed='placement '+key+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID'];rng=random.Random(seed);blocks=[]
        for _ in range(31):
            rng.shuffle(tags);block={}
            for t in tags+tags[::-1]:
                v=visit(t,reps);assert v[2:]==checks[t] and min(v[:2])>0
                z=block.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);z[0]+=v[0];z[1]+=v[1]
            blocks.append(block)
        cycles[key]=dict(seed=seed,reps=reps,checks={eng:checks['base',eng,'']for eng in engines},blocks=blocks);save('timings',cycles)
    save('complete',dict(complete=True,rows=len(cycles),images=images,neverd=m['neverd'],iced=m['iced_revision'],isa=platform.machine(),cpu=get('lscpu')))
