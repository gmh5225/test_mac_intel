import hashlib
import json
import subprocess as sp
import shutil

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
    for group_name in ('intel',):
        test = w/group_name
        run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/(group_name+'.cpp'),
            '-ldl','-o',test)
        outputs = {}
        for label in ('','raw-'):
            command=[test,w/(label+'base.so'),w/(label+'entry.so')]
            q=sp.run(command,text=True,capture_output=True)
            outputs[label]=dict(status=q.returncode,stderr=q.stderr,stdout=q.stdout)
            if q.returncode:
                debugger = shutil.which('gdb')
                if not debugger:
                    run('sudo','apt-get','-qq','update')
                    run('sudo','apt-get','-qq','install','-y','gdb')
                    debugger = shutil.which('gdb')
                q=sp.run([debugger,'--batch','-ex','run','-ex','bt 24','--args',*command],
                         text=True,capture_output=True,timeout=80)
                outputs[label].update(debug=q.stdout,debug_error=q.stderr)
        save('intel-exact-failure',outputs)
        exact[group_name]=outputs
    save('records',exact)
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
