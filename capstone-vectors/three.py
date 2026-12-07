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
        so = w/(tag+'.so')
        sp.run(['clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',
                lib,'-Wl,--no-whole-archive',*extra,'-Wl,--wrap=cs_decode_full_insn','-lm','-o',so],check=True)
        raw=w/('raw-'+tag+'.so')
        sp.run(['clang','-shared','-fPIC','-Wl,-z,defs','-I',base/'include',r/'bridge.c',
                '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-Wl,--wrap=cs_decode_full_insn',
                '-lm','-o',raw],check=True)
        if tag=='entry':
            test = w/'legacy-oracle'
            sp.run(['clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/'legacy-oracle.cpp',
                    '-ldl','-o',test],check=True)
            checked = list(map(int,get(test,w/'base.so',so).split()))
            assert checked==[1872000,1103520,0], checked
            save('legacy-oracle',checked)
            raw_checked=list(map(int,get(test,w/'raw-base.so',raw).split()))
            assert raw_checked[:2]==checked[:2],raw_checked
            save('raw-whole-archive',dict(total=raw_checked[0],accepted=raw_checked[1],direct=raw_checked[2]))
    register_oracle=w/'register-oracle'
    run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/'register-oracle.cpp','-ldl','-o',register_oracle)
    result=list(map(int,get(register_oracle,w/'base.so',w/'entry.so').split()))
    assert result[:2]==[13664256,1857336] and len(result)==14,result
    # The iterator hides a retained buffer when details are disabled.
    # It is safe for all six option states to use the same VMOVD record.
    assert result[2:]==[128]*12,result
    save('register-oracle',result)
    run('python3','-B',base/'suite/synctools/x86_att_register_forms.py','--check')
    generator=w/'generator'
    run('clang++','-O2','-std=c++17','-I',base/'include',base/'suite/synctools/x86_vector_output.cpp',
        lib,'-lm','-o',generator)
    for opt,table in (('i386-movd-register','I386MovdRegister'),
                      ('intel32-scalar','Intel32ScalarRows'),('intel32-mmx','Intel32MMXRows'),
                      ('att32-legacy','ATT32LegacyRows'),('att32-legacy-memory','ATT32LegacyMemoryRows')):
        assert sp.check_output([generator,'--'+opt]) == (base/('arch/X86/X86Gen'+table+'.inc')).read_bytes()
    save('generated-plan',dict(equal=True))
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
