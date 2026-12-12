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
                lib,'-Wl,--no-whole-archive',*extra,'-Wl,--wrap=cs_decode_full_insn','-Wl,--wrap=X86_get_insn_id','-lm','-o',so],check=True)
        raw=w/('raw-'+tag+'.so')
        sp.run(['clang','-shared','-fPIC','-Wl,-z,defs','-I',base/'include',r/'bridge.c',
                '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-Wl,--wrap=cs_decode_full_insn',
                '-lm','-o',raw],check=True)
        with_binary = get('nm', so).splitlines()
        no_binary = get('nm', raw).splitlines()
        has_reader = lambda data: any(row.endswith(' t X86_decodeEarlyEVEXScan') for row in data)
        assert has_reader(with_binary) 
        def here(path):
            result = {}
            for row in get('objdump','-t',path).splitlines():
                fields = row.split()
                if fields and fields[-1] == 'X86_decodeEarlyEVEXScan':
                    assert len(fields) >= 5
                    result[fields[0]] = fields[-3]
            return set(result.values())
        assert here(so) == {'.cs_x86_early_evex_scan'}
        assert here(raw) == {'.cs_x86_early_evex_scan_text'}
        if tag == 'entry':
            assert any(row.endswith(' t X86_lookupVex2BatchScan') for row in with_binary)
            strong = get('objdump','-t',so)
            weak = get('objdump','-t',raw)
            name = 'X86_lookupVex2BatchScan'
            assert any(row.endswith(name) and '.cs_x86_public_vex2_scan	' in row for row in strong.splitlines())
            assert any(row.endswith(name) and '.cs_x86_public_vex2_scan_text	' in row for row in weak.splitlines())
    exact = {}
    for group_name in ('intel',):
        test = w/group_name
        run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/(group_name+'.cpp'),
            '-ldl','-o',test)
        exact[group_name] = [list(map(int,get(test,w/(label+'base.so'),w/(label+'entry.so')).split()))
                             for label in ('','raw-') if group_name!='i386-vmovd' or label=='']
    save('records',exact)
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
