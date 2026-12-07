import hashlib
import json
import subprocess as sp


def group(r, w, base, build, lib, ice_lib, flags, save, m, cases):
    rd = lambda f: json.loads(f.read_bytes())
    get = lambda *a: sp.check_output(a, text=True).strip()
    run = lambda *a: sp.run(a, check=True)
    source = rd(r/'source.json')
    for tag, cfg in source.items():
        patch = r/(tag+'.patch')
        assert get('git','-C',base,'write-tree') == cfg['from_tree']
        assert hashlib.sha256(patch.read_bytes()).hexdigest() == cfg['sha256']
        if patch.stat().st_size:
            run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree') == cfg['tree']
        run('cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4')
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        layout = base/'arch/X86/X86PrinterAccess.ld'
        run('clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',
            lib,'-Wl,--no-whole-archive',helper,'-Wl,--wrap=X86_get_op_access','-Wl,--wrap=X86_option',
            '-Wl,--wrap=X86_postprinter','-Wl,--wrap=X86_scanNativeBatch','-Wl,-T,'+str(layout),
            '-Wl,--wrap=X86_decodeRegisterFallback32','-Wl,--wrap=X86_decodeATT32VectorMiss',
            '-Wl,--wrap=cs_decode_full_insn','-lm','-o',w/(tag+'.so'))
    test = w/'legacy-oracle'
    run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/'legacy-oracle.cpp',
        '-ldl','-o',test)
    checked = list(map(int,get(test,w/'base.so',w/'entry.so').split()))
    assert checked==[44945280,8507712,32256],checked
    save('legacy-oracle',checked)
    for name in ('sse', 'vzero'):
        test=w/(name+'-oracle')
        run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/(name+'-oracle.cpp'),
            '-ldl','-o',test)
        fields=list(map(int,get(test,w/'base.so',w/'entry.so').split()))
        assert len(fields)==3 and fields[0]>=fields[1]>=fields[2]>0, (name,fields)
        save(name+'-oracle',fields)
    generator = w/'generator'
    run('clang++','-O2','-std=c++17','-I',base/'include',base/'suite/synctools/x86_vector_output.cpp',
        lib,'-lm','-o',generator)
    inputs = (
        ('intel32-vex3-absolute','Intel32Vex3AbsoluteRows'),('intel32-vex3-narrow','Intel32Vex3NarrowRows'),
        ('intel32-vex3-extract','Intel32ExtractRows'),('att32-vex3-lanes','ATT32Vex3Lanes'),
        ('intel32-plain-memory','Intel32PlainMemoryRows'),('intel32-legacy-memory','Intel32LegacyMemoryRows'),
        ('att32-plain-memory','ATT32PlainMemoryRows'),('att32-legacy-memory','ATT32LegacyMemoryRows'),
    )
    for option,table in inputs:
        assert sp.check_output([generator,'--'+option]) == (base/('arch/X86/X86Gen'+table+'.inc')).read_bytes()
    save('generated-plan',dict(equal=True))
    save('complete',dict(complete=True,variants=source,reports=['base','entry']))
