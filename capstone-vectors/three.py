"""Compare matching decoder and formatter images with a common executable inode and two independent labels."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    get=lambda *a:sp.check_output(a,text=True).strip()
    stages=('base', 'remaining', 'window')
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
        # Change only the full decoder's construction counter in the count image,
        # then restore and hash the archive used for the timing images.
        core=base/'cs.c';original=core.read_text();site='\t\tMCInst_InitX86(&mci);';assert original.count(site)==1
        core.write_text(original.replace(site,'\t\textern unsigned long long path_count[3]; ++path_count[2];\n'+site))
        sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        obs=w/'visits'
        sp.run(['clang++','-O2','-std=c++17','-I',base,'-I',base/'include',r/'records.cpp',lib,*flags,'-o',obs],check=True)
        visits={}
        for name in ('openssl-ifma','openssl-expanded','libmvec-amd64','putty-32-0.85'):
            _,raw,idx,bits=cases[name+'/0']
            for detail in ('0','1'):
                lines=get(obs,raw,idx,bits,detail,'1').splitlines();summary=list(map(int,lines[0].split()))
                row=[line.split('\t')for line in lines[1:]]
                results={col[0]:int(col[4])for col in row if col[0]!='(invalid)'}
                count=sum(results.values())
                if name=='openssl-ifma':
                    assert summary[:2]==[3277,0]
                    assert all(results['vpmadd52'+f+'uq/vex3/mem']in ((308,) if stage=='base' or platform.machine()!='aarch64' else range(308)) for f in ('h','l'))
                visits[name+'/'+detail]=dict(summary=summary,full=count)
        save('full-visits-'+stage,visits)
        if platform.machine()=='aarch64':
            save('vex-machine-'+stage,{sym:get('objdump','-d','--disassemble='+sym,exe) for sym in ('writeVexBaseMemory','X86_decodeOutputMiss64')})
        core.write_text(original)
        sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        assert sha(lib)==images[stage]['archive']
    diff={}
    for a,b in zip(stages,stages[1:]):
        x,y=objects[a],objects[b];delta={name for name in x.keys()|y.keys() if x.get(name)!=y.get(name)}
        assert delta<=({'X86VectorFallback64.c.o'} if platform.machine()=='aarch64' else set()),(b,delta)
        if a=='base' and platform.machine()=='aarch64':assert delta
        assert bool(delta)==(images[a]['archive']!=images[b]['archive'])==(images[a]['executable']!=images[b]['executable'])
        diff[a+'/'+b]=sorted(delta)
    save('images',dict(stages=images,objects=objects,deltas=diff,spans=reports))
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    from foreign_program import compare
    compare(r,w,save)
    target=FixedProgram(w,'score',save);affinity=['setarch',platform.machine(),'-R'];cycles={}
    for case,(mode,f,index,bits)in cases.items():
        engines=('capstone','private','iced','fast')if mode else ('capstone','private','iced')
        tags=[(stage,engine,copy)for stage in stages for engine in engines for copy in ('','-copy')]
        def visit(tag,n):
            stage,engine,copy=tag;exe=target.select(stage+copy)
            return list(map(int,get(*affinity,exe,engine,str(mode),str(n),f,index,bits).split()))
        once={t:visit(t,1) for t in tags}
        assert len({tuple(s[2:5])for s in once.values()})==1
        reps=max(1,math.ceil(5e6/min(v[0]for v in once.values())))
        digests={t:visit(t,reps)[2:]for t in tags}
        expected={}
        if mode:
            for engine in ('capstone','private','bulk'):
                expected[engine]=list(map(int,get(w/'reference',engine,str(mode),str(reps),f,index,bits).split()))[2:]
            assert expected['capstone']==expected['bulk'],(case,expected)
        else:
            # The text-enabled bulk record retains the floating and integer compare families.
            # Suppress the text checksum only in this untimed scan reference.
            typed=list(map(int,get(w/'reference','bulk',str(mode),str(reps),f,index,bits).split()))[2:]
            expected={k:typed for k in ('bulk','capstone','private')}
        for stage,engine,copy in tags:
            want=digests['base',engine,'']
            assert digests[stage,engine,copy]==want,(case,stage,engine,digests[stage,engine,copy],want)
        save('oracle-'+case.replace('/','-'),dict(bulk=expected,checks={stage+'/'+engine:digests[stage,engine,'']for stage in stages for engine in engines}))
        rng=random.Random('three linked subjects '+case);blocks=[]
        for _ in range(17):
            rng.shuffle(tags);block={}
            for t in tags+tags[::-1]:
                sample=visit(t,reps);assert sample[2:]==digests[t] and min(sample[:2])>0
                count=block.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);count[0]+=sample[0];count[1]+=sample[1]
            blocks.append(block)
        cycles[case]=dict(reps=reps,checks={t[0]+'/'+t[1]+t[2]:v for t,v in digests.items()},blocks=blocks);save('timings',cycles)
    save('complete',dict(complete=True,rows=len(cycles),images=images,neverd=m['neverd'],iced=m['iced_revision'],isa=platform.machine(),cpu=get('lscpu')))

