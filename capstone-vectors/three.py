import hashlib, json, platform, subprocess as sp
from pathlib import Path
from public_clients import link
from public_samples import check_public
from elftools.elf.elffile import ELFFile

def group(r, w, base, build, lib, ice_lib, flags, save, m, cases):
    rd = lambda f: json.loads(f.read_bytes())
    sha = lambda b: hashlib.sha256(b).hexdigest()
    get = lambda *a: sp.check_output(a, text=True).strip()
    def run(*a):
        sp.run(a, check=True)
    host = platform.machine()
    spec = rd(r/'source.json')
    save('cpu', json.loads(get('lscpu','--json')))
    ref = None
    for tag, node in spec.items():
        assert get('git','-C',base,'write-tree') == node['from_tree']
        patch = r/(tag+'.patch')
        assert sha(patch.read_bytes()) == node['sha256']
        if patch.stat().st_size:
            run('git','-C',base,'apply','--index',patch)
            run('cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4')
        assert get('git','-C',base,'write-tree') == node['tree']
        objects = {n:sha(sp.check_output(['ar','p',lib,n])) for n in get('ar','t',lib).splitlines()}
        if ref is None:
            ref = objects
        else:
            assert set(ref) <= set(objects)
            assert set(objects)==set(ref)
            changed={n for n in objects if objects[n] != ref.get(n)}
            if tag=='bb':
                assert changed=={'X86Intel32VectorOutput.c.o', 'X86Intel64ScalarMiss.c.o', 'X86VectorFallback64.c.o', 'X86Vex3MemoryOutput.c.o', 'X86VectorOutput.c.o', 'X86Sse64Output.c.o', 'X86Vex32Output.c.o', 'X86PublicPackedIterator.c.o', 'X86PlainEvexOutput.c.o', 'X86ATTPlainEvexOutput.c.o', 'X86Mapping.c.o', 'X86GatherOutput64.c.o'},changed
                prev=objects
            else:
                changes=sorted(k for k in prev if prev[k]!=objects[k])
                expected={'arm': ['AArch64Mapping.c.o', 'PPCMapping.c.o', 'X86ImmediateOutput.c.o', 'X86VectorOutput.c.o', 'X86Vex32Output.c.o'], 'ppc': ['AArch64Mapping.c.o', 'PPCMapping.c.o', 'X86ImmediateOutput.c.o', 'X86VectorOutput.c.o', 'X86Vex32Output.c.o'], 'entry': ['AArch64Mapping.c.o', 'PPCMapping.c.o', 'X86ImmediateOutput.c.o', 'X86VectorOutput.c.o', 'X86Vex32Output.c.o']}
                assert changes==expected[tag],(tag,changes)
                save('changes-'+tag,dict(expected=expected[tag],actual=changes))
                prev=objects
        if tag=='arm':parent_members=objects
        if tag=='entry':
            assert sorted(k for k in parent_members if parent_members[k]!=objects[k])==[]
        save('objects-'+tag,objects)
        batch = w / 'x86-batch.o'
        batch.write_bytes(sp.check_output(['ar','p',lib,'X86BatchScan.c.o']))
        with batch.open('rb') as obj:
            symbols = ELFFile(obj)
            wanted = {sec.name: [sec['sh_size'], sha(sec.data())]
                      for sec in symbols.iter_sections() if sec['sh_flags'] & 4}
            publish = [sym.name for sym in symbols.get_section_by_name('.symtab').iter_symbols()
                       if sym.name == 'X86_readAMD64RepeatScanRecord']
            assert not publish
            save('batch-code-'+tag, wanted)
        batch.unlink()
        repeat = sp.check_output(['ar','p',lib,'X86PE32VectorScan.c.o'])
        assert b'decodeGenericScanOtherMode' in repeat
        run('python3','-B',base/'suite/synctools/alias_pattern_rows.py','--check')
        run('python3','-B',base/'suite/synctools/x86_mapping_counts.py','--check')
        run('python3','-B',base/'suite/synctools/x86_register_name_sizes.py','--check')
        for name in ('AArch64','RISCV','PPC','Mips'):
            member = w/(name+'-mapping.o')
            object_name = name+'Mapping.c.o'
            member.write_bytes(sp.check_output(['ar','p',lib,object_name]))
            function = name+('_set_detail_op_reg' if name=='AArch64' else '_add_cs_detail_0')
            output = get('objdump','-dr','--disassemble='+function,member)
            save(name+'-machine-'+tag,dict(operand_writer=output,hash=objects[object_name],
                symbols=get('nm','-S','--defined-only',member),sections=get('objdump','-h',member)))
            member.unlink()
        run('cmake','--build',build,'--target','capstone_x86_printer_access','--parallel','4')
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        metadata = {n:sha(sp.check_output(['ar','p',helper,n])) for n in get('ar','t',helper).splitlines()}
        name = 'X86ImplicitDetail64.c.o'
        if tag == 'base':
            original_metadata = metadata
        else:
            assert set(metadata) == set(original_metadata)
            assert {k for k in metadata if metadata[k]!=original_metadata[k]} == {'X86PublicScan.c.o','X86PrinterAccess.c.o'}
        if tag=='arm':original_helper=metadata
        if tag=='entry':assert {k for k in metadata if metadata[k]!=original_helper[k]}=={'X86PrinterAccess.c.o'}
        save('helper-'+tag, metadata)
        member = w / 'implicit.o'
        member.write_bytes(sp.check_output(['ar','p',helper,name]))
        with member.open('rb') as f:
            table = ELFFile(f).get_section_by_name('.cs_x86_implicit64_rodata')
            assert table['sh_size'] == 122376
            assert sha(table.data()) == 'bf578dbfc1285f888d882bda995d19fd21e134d1aecb231ed04bd0c2f6245676'
        member.unlink()
        linker = 'X86PrinterAccessAArch64.ld' if host=='aarch64' else 'X86PrinterAccess.ld'
        extra = [helper,'-Wl,--wrap=X86_get_op_access','-Wl,--wrap=X86_option','-Wl,--wrap=X86_postprinter',
                 '-Wl,-T,'+str(base/'arch/X86'/linker),
                 '-Wl,--wrap='+('X86_decodeI386Full' if host=='aarch64' else 'X86_scanNativeBatch')]
        if host=='x86_64':
            extra+=['-Wl,--wrap=cs_option','-Wl,--wrap=X86_decodeRegisterFallback32',
                    '-Wl,--wrap=X86_decodeATT32VectorMiss',
                    '-Wl,--undefined=X86_disasmIterText', '-Wl,--wrap=X86_getInstructionAfterExtensions']
        if host == 'x86_64':
            extra += ['-Wl,--wrap=X86_get_insn_id']
        link(r,w,base,lib,[*flags,*extra],tag,save)
        check=w/('map-rows-'+tag)
        run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_AARCH64','-DCAPSTONE_HAS_ARM','-DCAPSTONE_HAS_X86',
            '-DCAPSTONE_HAS_POWERPC','-DX86_MIXED_PUBLIC_ITER_ROUTE','-DCAPSTONE_HAS_MIPS','-DCAPSTONE_HAS_RISCV','-DCAPSTONE_USE_SYS_DYN_MEM',
            '-I',base,'-I',base/'include',r/'rows.c',lib,*flags,*extra,'-lm','-o',check)
        proof=list(map(int,get(check).split()))
        assert proof==[8264,1700,49584]
        save('rows-'+tag,proof)
        output=w/('map-power-'+tag)
        run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_AARCH64','-DCAPSTONE_HAS_ARM','-DCAPSTONE_HAS_X86',
            '-DCAPSTONE_HAS_POWERPC','-DX86_MIXED_PUBLIC_ITER_ROUTE','-DCAPSTONE_HAS_MIPS','-DCAPSTONE_HAS_RISCV','-DCAPSTONE_USE_SYS_DYN_MEM',
            '-I',base,'-I',base/'include',r/'power.c',lib,*flags,*extra,'-lm','-o',check)
        pw=list(map(int,get(check,output).split()))
        assert pw==[3025,1946,48400]
        key=dict(shape=pw,size=output.stat().st_size,sha256=sha(output.read_bytes()))
        if tag=='base':
            power_ref=key
            saved=output
        else:
            assert key==power_ref
            run('cmp',saved,output)
            output.unlink()
        if tag=='entry':saved.unlink()
        check.unlink()
        save('ppc-rows-'+tag,key)
        run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_AARCH64','-DCAPSTONE_HAS_ARM','-DCAPSTONE_HAS_X86',
            '-DCAPSTONE_HAS_POWERPC','-DX86_MIXED_PUBLIC_ITER_ROUTE','-DCAPSTONE_HAS_MIPS','-DCAPSTONE_HAS_RISCV','-DCAPSTONE_USE_SYS_DYN_MEM',
            '-I',base,'-I',base/'include',r/'values.c',lib,*flags,*extra,'-lm','-o',check)
        values=list(map(int,get(check).split()))
        assert values==[3025,4683,529,375264,0]
        save('values-'+tag,values)
        check.unlink()
        with (w/('api-'+tag)).open('rb') as data:
            elf=ELFFile(data)
            if host == 'x86_64':
                assert elf.get_section_by_name('.cs_x86_i386_text') is not None
                assert elf.get_section_by_name('.cs_x86_amd64_text') is not None
                assert elf.get_section_by_name('.cs_mips_mixed_scan') is not None
            names = ('RISCV_add_cs_detail_0','ARM_getInstruction','cs_disasm_iter','cs_disasm_iter_default','X86_disasmIterPacked32','X86_disasmIterPacked64','tryScalarOutput64','writeScalarImmediate64','writeUnsignedRegisterImmediate','AArch64_getInstruction',
                     'PPC_getInstruction','Mips_getInstruction','RISCV_getInstruction',
                     'printRegName','printRegNameAlt','RISCV_appendRegister','RISCV_appendLongRegister','cs_decode_full_insn','map_insn_id','X86_disasmIterText','X86_getInstruction','decodeScanResultFallback','X86_scanBatch','X86_scanCallTarget')
            symbols=elf.get_section_by_name('.symtab')
            save('elf-'+tag,dict(sections={s.name:{'address':s['sh_addr'],'size':s['sh_size'],'sha256':sha(s.data())}
                                                 for s in elf.iter_sections() if s.name.startswith('.cs_') or s.name in ('.text','.rodata','.cs_x86_public_vex2_scan','.data.rel.ro','.eh_frame','.eh_frame_hdr','.cs_alias_pattern_rows','.cs_alias_lookup','.cs_alias_pattern_lookup','.cs_ppc_alias_text','.cs_ppc_operand_numbers','.cs_x86_i386_text','.cs_x86_att_shift','.cs_x86_att_move_text','.cs_x86_att_vex2_codecs','.cs_x86_intel32_vector','.cs_x86_intel32_word_shuffle','.cs_x86_amd64_repeat_scan','.cs_x86_pe32_fallback','.cs_riscv_mixed_scan','.cs_arm_mixed_scan','.cs_mips_mixed_scan','.cs_x86_implicit64','.cs_aarch64_mixed_scan','.cs_x86_att_word_shuffle','.cs_x86_att_plain32_text','.got','.got.plt','.cs_x86_public_iter_text','.cs_x86_public_iter_rodata','.cs_x86_amd64_immediate','.cs_x86_amd64_text','.cs_x86_amd64_rodata','.cs_x86_legacy16_text','.cs_x86_legacy16_rodata','.cs_x86_amd64_vector_entry','.cs_x86_vex3_memory_text','.cs_x86_vector_fallback64_text','.cs_x86_amd64_legacy_compare','.cs_x86_scalar64_register_miss','.cs_x86_att_vex3_lanes','.cs_x86_att_vex2_codecs','.cs_x86_att_alu','.cs_x86_single_scan','.cs_x86_early_evex_scan')},
                                      loads=[list(seg.header.values()) for seg in elf.iter_segments() if seg['p_type']=='PT_LOAD']))
            if tag in ('arm','entry'):
                fn,=symbols.get_symbol_by_name('X86_writeATT32Legacy')
                sec=elf.get_section(fn['st_shndx']);assert sec.name=='.cs_x86_att_legacy32'
                at=fn['st_value']-sec['sh_addr'];size=fn['st_size'];blob=sec.data()
                assert size==dict(arm=2660,entry=2660)[tag]and 0==at and at+2660<=len(blob)
                assert len(blob)==7457
                assert sha(blob[2672:7280])==['d9b4e790d5a1972884c19ffa53cc72bda91a4595571eb0def07cba9ec07d692c', '31ca00882f7a27eda0acf73fa1d0e6693ed03f8b290f102387d62bea530998b3'][int(tag=='entry')]
                bounds=dict(address=fn['st_value'],start=at,end=at+2660,length=len(blob),
                            outside=sha(blob[2660:2672]+blob[6512:]))
                if tag=='arm':common=bounds
                else:assert bounds==common
                save('window-'+tag,dict(bounds=bounds,size=size,tables=sha(blob[2672:7280]),inside=sha(blob[at:at+size])))
            functions = {}
            for name in ('cs_disasm_iter','X86_disasmIterPacked32','X86_disasmIterPacked64','cs_decode_full_insn','decodeScanResultFallback','decodeInstructionScan','decodeInstructionFull','X86_getInstruction','X86_getInstructionAfterExtensions','X86_scanBatch','X86_disasmIterText','AArch64_getInstruction','PPC_getInstruction','readModRM'):
                candidates = symbols.get_symbol_by_name(name) or []
                assert len(candidates) == 1, (name, candidates)
                symbol = candidates[0]
                sec = elf.get_section(symbol['st_shndx'])
                start = symbol['st_value'] - sec['sh_addr']
                functions[name] = sha(sec.data()[start:start + symbol['st_size']])
            if tag in spec:
                alias, = symbols.get_symbol_by_name('cs_disasm_iter_default')
                sec = elf.get_section(alias['st_shndx'])
                i = alias['st_value'] - sec['sh_addr']
                functions['cs_disasm_iter_default']=sha(sec.data()[i:i+alias['st_size']])
            more={}
            for fn in ('PPC_set_detail_op_imm','PPC_set_detail_op_reg','PPC_get_detail_op','PPC_set_detail_op_mem','getA64ScanInstruction','AArch64_getInstructionDetail','AArch64_LLVM_getInstruction','AArch64_set_instr_map_data','AArch64_printer','AArch64_LLVM_printInstruction','AArch64_selectScanDecoder','AArch64_getInstruction','AArch64_reg_access','map_cs_id','map_implicit_reads','map_implicit_writes','map_groups','PPC_map_detail','PPC_printer','PPC_set_public_id','PPC_check_updates_cr0','PPC_set_short_metadata','PPC_LLVM_getInstruction','PPC_LLVM_printInst','ARM_getInstructionDetail','ARM_LLVM_getInstruction','RISCV_add_cs_detail_0','Mips_printInst','ARM_printer','ARM_printInst','X86_getInstruction','X86_disasmIterText','PPC_getInstruction','PPC_set_instr_map_data','cs_regs_access','X86_reg_access','cs_disasm_iter','cs_disasm_iter_default','Mips_getInstruction','ARM_getInstruction','RISCV_getInstruction','X86_disasmIterPacked32','X86_disasmIterPacked64','AArch64_mapping_padding','PPC_mapping_padding','PPC_short_metadata_extent'):
                for s in symbols.get_symbol_by_name(fn) or []:
                    if not isinstance(s['st_shndx'],int) or not s['st_size']:continue
                    sec=elf.get_section(s['st_shndx']);lo=s['st_value']-sec['sh_addr']
                    more.setdefault(fn,[]).append([s['st_value'],s['st_size'],sha(sec.data()[lo:lo+s['st_size']])])
            save('path-'+tag,more)
            save('entry-code-'+tag, functions)
            save('addresses-'+tag,{n: sorted({(s['st_value'],s['st_size']) for s in (symbols.get_symbol_by_name(n) or [])}) for n in names})
        run('clang','-shared','-fPIC','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive',*extra,'-lm','-o',w/(tag+'.so'))
    # The NeverD wrapper builds the Capstone library without its test targets.
    # Link the existing unit source against the exact archive under measurement.
    test=w/'sstream-unit'
    run('clang','-std=gnu11','-O2','-I',base/'include','-I',base/'tests'/'unit'/'include',
        base/'tests/unit/sstream.c',lib,*flags,*extra,'-lm','-o',test)
    run(test)
    save('sstream-test',dict(passed=True))
    for unit in rd(r/'protocol.json')['units']:
        run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_AARCH64','-DCAPSTONE_HAS_POWERPC','-DCAPSTONE_HAS_X86','-I',base/'include','-I',base/'tests'/'unit'/'include',
            base/('tests/unit/'+unit+'.c'),lib,*flags,*extra,'-lm','-o',test)
        run(test)
        save('unit-'+unit,dict(passed=True))
    run('clang','-std=gnu11','-O3','-DNDEBUG','-DCAPSTONE_HAS_AARCH64','-DCAPSTONE_HAS_ARM','-DCAPSTONE_HAS_X86',
        '-DCAPSTONE_HAS_POWERPC','-DX86_MIXED_PUBLIC_ITER_ROUTE','-DCAPSTONE_HAS_MIPS','-DCAPSTONE_HAS_RISCV','-DCAPSTONE_USE_SYS_DYN_MEM',
        '-I',base,'-I',base/'include',r/'oracle.c',lib,*flags,*extra,'-lm','-o',test)
    measured=get(test,'1').splitlines()
    assert measured==['be='+str(i)+' step=1 compared=83886080 accepted=83886080 callbacks=83886080'for i in range(2)]
    save('exhaustive',measured)
    test.unlink()
    check_public(r,w,base,cases,save,host)
    save('complete',dict(complete=True,source=spec,isa=host))
