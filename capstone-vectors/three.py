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
            assert set(objects)-set(ref)=={'X86PublicPackedIterator.c.o'} and set(ref)<=set(objects)
            changed={n for n in objects if objects[n] != ref.get(n)}
            assert changed=={'cs.c.o','X86DisassemblerDecoder.c.o','X86PE32VectorScan.c.o','X86Sse64Output.c.o','X86Vex32Output.c.o','X86PublicPackedIterator.c.o'}, changed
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
            assert metadata == original_metadata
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

        # Diagnostic: price the old and new allocation classes independent of code
        # placement. No mode, reader, instruction or record size changes.
        if tag!='previous':
            import shlex
            cs=next(c for c in rd(build/'compile_commands.json') if Path(c['file']).name=='cs.c')
            body=(base/'cs.c').read_text()
            assert body.count('ud = cs_mem_calloc(1, sizeof(*ud));')==1
            control=body.replace('ud = cs_mem_calloc(1, sizeof(*ud));','ud = cs_mem_calloc(1, sizeof(*ud) + sizeof(void *));')
            obj=w/'cs.c.o'
            args=shlex.split(cs['command'])
            args[args.index('-o')+1]=str(obj)
            (base/'cs.c').write_text(control)
            try: sp.run(args,cwd=cs['directory'],check=True)
            finally:
                (base/'cs.c').write_text(body)
                run('git','-C',base,'update-index','--refresh')
            import shutil
            diag=w/'libcapstone.a';shutil.copyfile(lib,diag)
            run('ar','r',diag,obj)
            link(r,w,base,diag,[*flags,*extra],tag+'alloc',save)
            diag.unlink();obj.unlink()
    check_public(r,w,base,cases,save,host)
    save('complete',dict(complete=True,source=spec,isa=host))
