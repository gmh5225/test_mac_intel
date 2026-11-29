"""Compare matching decoder and formatter images with a common executable inode and two independent labels."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    get=lambda *a:sp.check_output(a,text=True).strip()
    stages=('base', 'scoped', 'fixed', 'shared')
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
        exe=w/('score-'+stage);exe.chmod(0o755);shutil.copyfile(exe,w/('score-'+stage+'-copy'))
        members=get('ar','t',lib).splitlines();assert len(members)==len(set(members))
        objects[stage]={name:hashlib.sha256(sp.check_output(['ar','p',lib,name])).hexdigest() for name in members}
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
            names.update(('X86_decodeFixedRecord32','X86_decodeFixedRecord64','X86_decodePublicRecord','decodeEVEXRegisters64','decodeEVEXInstruction','decodeInstructionScan','decodeInstructionFull','X86_decodeRegisterFallback32','X86_disasmIter','X86_scanBatch'))
            for z in el.get_section_by_name('.symtab').iter_symbols():
                if z.name in names and z.entry.st_size and isinstance(z.entry.st_shndx,int):
                    sec=el.get_section(z.entry.st_shndx);start=z.entry.st_value-sec['sh_addr'];raw=sec.data()[start:start+z.entry.st_size]
                    positions[z.name]=[z.entry.st_value,z.entry.st_size,hashlib.sha256(raw).hexdigest()]
            assert {'X86_disasmIter32','X86_decodeOutputMiss32','cs_disasm_iter'}<=positions.keys() and 'decodeEVEXRegisters64' not in positions
            assert positions['X86_disasmIterText'][0]!=positions['cs_disasm_iter'][0]
            assert ('X86_decodePublicRecord' in positions)==(stage=='fixed' or stage=='scoped' and platform.machine()=='x86_64')
            assert all((k in positions)==(stage in ('fixed','shared')) for k in ('X86_decodeFixedRecord32','X86_decodeFixedRecord64'))
            images[stage]['functions']=positions
        spans={}
        for k,(mode,raw,idx,bits)in cases.items():
            if mode:continue
            audit=get(exe,'audit','0','1',raw,idx,bits);rows=[list(map(int,l.split()))for l in audit.splitlines()]
            assert all(z[3]==z[4] and z[1]==z[5]for z in rows)
            spans[k]=[hashlib.sha256(audit.encode()).hexdigest(),len(rows),sum(z[4]for z in rows)]
        assert not reports or reports['base']==spans;reports[stage]=spans
    diff={}
    assert len(objects['base'])==60
    for tag in stages[1:]:
        before,after=objects['base'],objects[tag];all_names=set(before)|set(after)
        changed={k for k in all_names if before.get(k)!=after.get(k)}
        if tag=='scoped' and platform.machine()=='aarch64':
            assert not changed and images['base']['archive']==images[tag]['archive'] and images['base']['executable']==images[tag]['executable']
        else:
            assert changed and changed<={'X86PublicOutput.c.o','X86DisassemblerDecoder.c.o','X86Vex32Output.c.o','X86Sse64Output.c.o','cs.c.o','X86MemoryFallback32.c.o','X86VectorFallback64.c.o','X86RegisterFallback32.c.o','X86OutputIterator.c.o','X86BatchScan.c.o'},(tag,changed)
        diff['base/'+tag]=sorted(changed)
    save('images',dict(stages=images,objects=objects,deltas=diff,spans=reports))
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
        assert all(digests[t]==digests[('base',t[1],'')]for t in tags)
        rng=random.Random('three linked subjects '+case);blocks=[]
        for _ in range(17):
            rng.shuffle(tags);block={}
            for t in tags+tags[::-1]:
                sample=visit(t,reps);assert sample[2:]==digests[t] and min(sample[:2])>0
                count=block.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);count[0]+=sample[0];count[1]+=sample[1]
            blocks.append(block)
        cycles[case]=dict(reps=reps,checks={t[0]+'/'+t[1]+t[2]:v for t,v in digests.items()},blocks=blocks);save('timings',cycles)
    save('complete',dict(complete=True,rows=len(cycles),images=images,neverd=m['neverd'],iced=m['iced_revision'],isa=platform.machine(),cpu=get('lscpu')))

