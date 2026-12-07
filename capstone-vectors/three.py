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
    for name in ('vzero',):
        test=w/(name+'-oracle')
        run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/(name+'-oracle.cpp'),
            '-ldl','-o',test)
        fields=list(map(int,get(test,w/'base.so',w/'entry.so').split()))
        assert len(fields)==3 and fields[0]>=fields[1]>=fields[2]>0, (name,fields)
        save(name+'-oracle',fields)
    save('complete',dict(complete=True,variants=source,reports=['base','entry']))
