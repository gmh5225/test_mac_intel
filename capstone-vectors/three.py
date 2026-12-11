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
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        test = w / ('mapping-domain-' + tag)
        run('clang','-std=c11','-O2','-I',base,'-I',base/'include',
            r/'mapping-domain.c','-Wl,--wrap=X86_get_insn_id',helper,lib,*flags,'-lm','-o',test)
        saved = get(test)
        assert saved == str(7 * 3 * 65536), saved
        save('compared-'+tag, dict(rows=int(saved)))
    save('complete', dict(complete=True, source=rd(r/'source.json')))
