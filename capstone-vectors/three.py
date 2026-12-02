"""Compare matching decoder and formatter images with a common executable inode and two independent labels."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    get=lambda *a:sp.check_output(a,text=True).strip()
    stages=('base', 'address')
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
        from io import BytesIO
        from elftools.elf.elffile import ELFFile
        record_obj=ELFFile(BytesIO(sp.check_output(['ar','p',lib,'X86DisassemblerDecoder.c.o'])))
        record_sections={sec.name:dict(bytes=sec['sh_size'],alignment=sec['sh_addralign'],sha256=hashlib.sha256(sec.data()).hexdigest()) for sec in record_obj.iter_sections() if sec['sh_flags'] & 2 and sec['sh_size']}
        save('record-sections-'+stage,record_sections)
        original=json.loads((r/'archive-members.json').read_bytes())[platform.machine()]
        assert names==original
        save('members-'+stage,names)
        images[stage]=dict(commit=previous,archive=sha(lib),executable=sha(exe))
        from public_clients import link
        link(r,w,base,lib,flags,stage,save)
        from domain import measure
        measure(r,w,base,build,lib,stage,cases,save)
        assert sha(lib)==images[stage]['archive']

        from elftools.elf.elffile import ELFFile
        with exe.open('rb')as f:
            el=ELFFile(f)
            names={'X86_disasmIterText','X86_disasmIter32','X86_decodeOutputMiss32','X86_decodeOutputMiss64','X86_writeVexRegisterImmediate','X86_decodeVexOutputMiss64','cs_disasm_iter','cs_decode_full_insn','X86_getInstruction','decodeFullRecord','X86_ATT_printInst','printInstruction'}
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
            assert 'decodeInstructionFull' in positions and 'X86_getInstruction' in positions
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
        assert delta=={'X86IntelInstPrinter.c.o','X86IntelInstPrinterPrechecked.c.o'},(a,b,delta)
        assert bool(delta)==(images[a]['archive']!=images[b]['archive'])==(images[a]['executable']!=images[b]['executable'])
        diff[a+'/'+b]=sorted(delta)
    save('images',dict(stages=images,objects=objects,deltas=diff,spans=reports))
    sib='X86_Intel_printBaseDisplacement'
    owners={}
    for obj in sorted(diff['base/address']):
        item=ELFFile(BytesIO(sp.check_output(['ar','p',lib,obj])))
        matches=[sym for sym in item.get_section_by_name('.symtab').iter_symbols() if sym.name==sib]
        assert len(matches)==1,(obj,len(matches))
        symbol=matches[0]
        section=symbol['st_shndx']
        owners[obj]=[item.get_section(section).name if isinstance(section,int) else section,symbol['st_size']]
    assert owners['X86IntelInstPrinter.c.o'][0]=='.cs_x86_intel_address_text' and owners['X86IntelInstPrinter.c.o'][1]>0
    assert owners['X86IntelInstPrinterPrechecked.c.o']==['SHN_UNDEF',0]
    save('writer-ownership',owners)

    get('clang','-std=c11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include','-I',r,r/'stream.c',lib,'-o',w/'streams')
    streams=list(map(int,get(w/'streams').split()));assert streams==[3386880,304704]
    proofs={'stream':streams}
    for source,expect in [('memory-records.cpp',[995328,748152,374076]),('callbacks.cpp',None)]:
        exe=w/'memory-proof';get('clang++','-std=c++17','-O2','-I',base/'include',r/source,'-ldl','-o',exe)
        result=list(map(int,get(exe,w/'base-abi.so',w/'address-abi.so').split()))
        if expect:assert result==expect,result
        else:assert result[0]==17496 and result[1]>2000,result
        proofs[source]=result
    save('memory-proofs',proofs)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    import public_clients
    public_clients.compare(w,cases,save,stages)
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
    target=FixedProgram(w,'att',save);reports={}
    for name in ('openssl-ifma','openssl-expanded','putty-32-0.85','putty-complete','libmvec-amd64'):
        for detail in (1,2):
            mode,f,index,bits=cases[name+'/'+str(detail)]
            tags=[(stage,engine,copy)for stage in stages for engine in ('private','capstone') for copy in ('','-copy')]
            once={t:visit(t,1) for t in tags};assert len({tuple(s[2:]) for s in once.values()})==1
            reps=max(1,math.ceil(9e6/min(v[0]for v in once.values())));digests={t:visit(t,reps)[2:]for t in tags}
            assert len({tuple(v)for v in digests.values()})==1
            seed='AT&T linked programs '+name+str(detail)+' '+os.environ.get('RUNNER_NAME',platform.node())+' '+os.environ['GITHUB_RUN_ID'];rng=random.Random(seed);save('att-seed-'+name+'-'+str(detail),seed);blocks=[]
            for _ in range(23):
                rng.shuffle(tags);block={}
                for t in tags+tags[::-1]:
                    v=visit(t,reps);assert v[2:]==digests[t]
                    sums=block.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);sums[0]+=v[0];sums[1]+=v[1]
                blocks.append(block)
            reports[name+'/'+str(detail)]=dict(reps=reps,checksum=next(iter(digests.values())),blocks=blocks);save('att-timings',reports)
    save('complete',dict(complete=True,rows=len(cycles),images=images,neverd=m['neverd'],iced=m['iced_revision'],isa=platform.machine(),cpu=get('lscpu')))

