import hashlib
import json
import shlex
import subprocess as sp


def group(r, w, base, build, lib, ice_lib, flags, save, m, cases):
    from openblas import prepare
    rd = lambda f: json.loads(f.read_bytes())
    get = lambda *a: sp.check_output(a, text=True).strip()
    specs = rd(r/'source.json')
    blas, metadata = prepare(w, rd(r/'openblas.json'))
    save('openblas-inputs',metadata)
    for name in ('libjpeg-pe32-sse2','libjpeg-pe32-avx2','libmvec-amd64','putty-32-0.85'):
        _, buf, spans, width = cases[name+'/0']
        blas[name] = buf, spans, width
    for tag, cfg in specs.items():
        patch = r/(tag+'.patch')
        assert get('git','-C',base,'write-tree') == cfg['from_tree']
        assert hashlib.sha256(patch.read_bytes()).hexdigest() == cfg['sha256']
        if patch.stat().st_size:
            sp.run(['git','-C',base,'apply','--index',patch],check=True)
        assert get('git','-C',base,'write-tree') == cfg['tree']
        sp.run(['cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4'],check=True)
        cc, = [x for x in rd(build/'compile_commands.json') if x['file'].endswith('/X86Vex32Output.c')]
        cmd = shlex.split(cc['command'])
        obj=w/('fallback-'+tag+'.o')
        sp.run([*cmd[:cmd.index('-o')],'-I',base,'-c',r/'fallback.c','-o',obj],cwd=cc['directory'],check=True)
        layout = base/'arch/X86/X86PrinterAccess.ld'
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        wraps = ['X86_get_op_access','X86_option','X86_postprinter','X86_scanNativeBatch','cs_decode_full_insn']
        extra = [helper,*['-Wl,--wrap='+name for name in wraps],'-Wl,-T,'+str(layout)]
        exe = w/('census-'+tag)
        sp.run(['clang++','-O2','-std=c++17','-I',base/'include',r/'census.cpp',obj,lib,*flags,*extra,'-o',exe],check=True)
        output = {}
        for name,(binary,spans,width) in blas.items():
            rows, misses = {}, {}
            invalid = 0
            for line in get(exe,binary,spans,width).splitlines():
                cols = line.split('\t')
                if cols[0]=='invalid':
                    invalid = int(cols[1])
                elif cols[0]=='count':
                    rows[cols[1]] = tuple(map(int,cols[2:]))
                else:
                    assert cols[0]=='miss' and len(cols)==4
                    misses.setdefault(cols[1],{})[cols[2]]=int(cols[3])
            accepts=sum(x[0] for x in rows.values())
            full=sum(sum(encodings.values()) for encodings in misses.values())
            assert 0 < full < accepts, (name,accepts,full)
            assert accepts-full == sum(x[1] for x in rows.values())
            output[name]=dict(rows=rows,misses=misses,accepted=accepts,full=full,invalid=invalid)
        save('census-'+tag,output)
        exe.unlink()
        obj.unlink()
    save('complete',dict(complete=True,variants=specs,reports=['base','entry']))
