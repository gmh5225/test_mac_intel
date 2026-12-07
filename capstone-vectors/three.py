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
    exact = {}
    for group_name in ('i386-sse','i386-vmovd','amd64-vex','amd64-fma'):
        test = w/group_name
        run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/(group_name+'.cpp'),
            '-ldl','-o',test)
        exact[group_name] = [list(map(int,get(test,w/(label+'base.so'),w/(label+'entry.so')).split()))
                             for label in ('','raw-') if group_name!='i386-vmovd' or label=='']
    save('records',exact)
    run('python3','-B',base/'suite/synctools/alias_pattern_rows.py','--check')
    run('python3','-B',base/'suite/synctools/x86_att_register_forms.py','--check')
    generator=w/'generator'
    run('clang++','-O2','-std=c++17','-I',base/'include',base/'suite/synctools/x86_vector_output.cpp',
        lib,'-lm','-o',generator)
    generated = {}
    for option,table in (('i386-movd-register','I386MovdRegister'),
                         ('intel32-scalar','Intel32ScalarRows'),('intel32-mmx','Intel32MMXRows'),
                         ('att32-legacy','ATT32LegacyRows'),('att32-legacy-memory','ATT32LegacyMemoryRows'),
                         ('vex-register-immediates','VexRegisterImmediates'),('evex-fma-memory64','EvexFmaMemory64')):
        path=base/'arch'/'X86'/('X86Gen'+table+'.inc')
        data=sp.check_output([generator,'--'+option])
        assert data==path.read_bytes(),path
        generated[path.name] = hashlib.sha256(data).hexdigest()
    save('generated-plan',generated)
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
