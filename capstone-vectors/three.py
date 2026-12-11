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
        extra += ['-Wl,--wrap=X86_decodeRegisterFallback32','-Wl,--wrap=X86_decodeATT32VectorMiss','-Wl,--wrap=X86_getInstructionAfterExtensions']
        extra += ['-Wl,--wrap=X86_get_insn_id','-Wl,--wrap=cs_option']
        so = w/(tag+'.so')
        sp.run(['clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',
                lib,'-Wl,--no-whole-archive',*extra,'-lm','-o',so],check=True)
        raw=w/('raw-'+tag+'.so')
        sp.run(['clang','-shared','-fPIC','-Wl,-z,defs','-I',base/'include',r/'bridge.c',
                '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive',
                '-lm','-o',raw],check=True)
    exact = {}
    for group_name in ('intel',):
        test = w/group_name
        run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/(group_name+'.cpp'),
            '-ldl','-o',test)
        exact[group_name] = [list(map(int,get(test,w/(label+'base.so'),w/(label+'entry.so')).split()))
                             for label in ('','raw-') if group_name!='i386-vmovd' or label=='']
    save('records',exact)
    for tag in ('base', 'entry'):
        # The paired guarded inputs cover every map/byte combination sampled
        # above. The release's GFNI displacement oracle additionally pins the
        # expected absolute displacement and both printer representations.
        oracle = w / ('gfni-' + tag)
        run('clang','-O2','-I',base/'include',base/'tests/unit/x86_gfni_broadcast_detail.c',
            '-Wl,-rpath,'+str(w),w/(tag+'.so'),'-o',oracle)
        run(oracle)
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
