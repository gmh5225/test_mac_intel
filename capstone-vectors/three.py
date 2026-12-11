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
        extra += ['-Wl,--wrap=X86_decodeRegisterFallback32','-Wl,--wrap=X86_decodeATT32VectorMiss','-Wl,--wrap=X86_getInstructionAfterExtensions','-Wl,--wrap=cs_option','-Wl,--wrap=X86_get_insn_id']
        so = w/(tag+'.so')
        sp.run(['clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',
                lib,'-Wl,--no-whole-archive',*extra,'-Wl,--wrap=cs_decode_full_insn','-lm','-o',so],check=True)
        raw=w/('raw-'+tag+'.so')
        sp.run(['clang','-shared','-fPIC','-Wl,-z,defs','-I',base/'include',r/'bridge.c',
                '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-Wl,--wrap=cs_decode_full_insn',
                '-lm','-o',raw],check=True)
    exact = {}
    for group_name in ('i386-word-shuffle',):
        test = w/group_name
        run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/(group_name+'.cpp'),
            '-ldl','-o',test)
        exact[group_name] = [list(map(int,get(test,w/(label+'base.so'),w/(label+'entry.so')).split()))
                             for label in ('','raw-')]
    emitter = w/'x86-vector-output'
    run('clang++','-O2','-std=c++17','-I',base/'include',base/'suite/synctools/x86_vector_output.cpp',
        lib,'-lm','-o',emitter)
    regenerated = get(emitter,'--att32-word-shuffle')
    assert regenerated == (base/'arch/X86/X86GenATT32WordShuffleRows.inc').read_text().strip()
    save('generated',dict(equal=True,sha256=hashlib.sha256((regenerated+'\n').encode()).hexdigest()))
    save('records',exact)
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
