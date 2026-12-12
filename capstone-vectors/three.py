import hashlib
import json
import subprocess as sp

def group(r, w, base, build, lib, ice_lib, flags, save, m, cases):
    rd = lambda f: json.loads(f.read_bytes())
    get = lambda *a: sp.check_output(a, text=True).strip()
    run = lambda *a: sp.run(a, check=True)
    for tag, cfg in rd(r/'source.json').items():
        patch = r/(tag+'.patch')
        assert get('git','-C',base,'write-tree') == cfg['from_tree']
        assert hashlib.sha256(patch.read_bytes()).hexdigest() == cfg['sha256']
        if patch.stat().st_size:
            sp.run(['git','-C',base,'apply','--index',patch],check=True)
        assert get('git','-C',base,'write-tree') == cfg['tree']
        sp.run(['cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4'],check=True)
        layout = base/'arch/X86/X86PrinterAccess.ld'
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        extra = [helper,'-Wl,--wrap=X86_get_op_access','-Wl,--wrap=X86_option',
                 '-Wl,--wrap=X86_postprinter','-Wl,--wrap=X86_scanNativeBatch','-Wl,-T,'+str(layout)]
        extra += ['-Wl,--wrap=X86_decodeRegisterFallback32','-Wl,--wrap=X86_decodeATT32VectorMiss']
        extra+=['-Wl,--wrap=X86_getInstructionAfterExtensions']
        so = w/(tag+'.so')
        sp.run(['clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',
                lib,'-Wl,--no-whole-archive',*extra,'-Wl,--wrap=cs_decode_full_insn','-Wl,--wrap=X86_get_insn_id','-Wl,--wrap=X86_decodeIteratorFullRecord','-lm','-o',so],check=True)
        raw=w/('raw-'+tag+'.so')
        sp.run(['clang','-shared','-fPIC','-Wl,-z,defs','-I',base/'include',r/'bridge.c',
                '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-Wl,--wrap=cs_decode_full_insn',
                '-lm','-o',raw],check=True)
        for binary in (so, raw):
            names = [row.split()[-1] for row in get('nm', binary).splitlines() if row.split()]
            assert names.count('X86_Intel_printInstructionPrechecked') == 1
            # The raw whole archive contains the wrapper symbol as unused code.
            # Check the linked call target, not just symbol retention.
            linked = get('objdump', '-d', '--disassemble=cs_disasm_iter', binary)
            wrapped = '__wrap_X86_decodeIteratorFullRecord'
            raw = 'X86_decodeIteratorFullRecord'
            expected = 'cs_decode_full_insn' if tag == 'base' else (wrapped if binary == so else raw)
            chosen = [n for n in (wrapped, raw, 'cs_decode_full_insn') if f'<{n}>' in linked or f'<{n}@plt>' in linked]
            assert chosen == [expected], (tag, str(binary), expected, chosen)
            save(f'call-{tag}-{binary == so}', dict(target=expected))
        run('python3','-B',base/'suite/synctools/x86_printer_dispatch.py','--check')
        run('python3','-B',base/'suite/synctools/x86_register_name_sizes.py','--check')
        run('python3','-B',base/'tests/unit/test_x86_register_name_sizes.py')
        run('python3','-B',base/'suite/synctools/x86_att_register_forms.py','--check')
    exact = {}
    for group_name in ('intel',):
        test = w/group_name
        run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/(group_name+'.cpp'),
            '-ldl','-o',test)
        exact[group_name] = [list(map(int,get(test,w/(label+'base.so'),w/(label+'entry.so')).split()))
                             for label in ('','raw-') if group_name!='i386-vmovd' or label=='']
    save('records',exact)
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
