from pathlib import Path
import hashlib
import json
import subprocess as sp

def group(r, w, base, build, lib, ice_lib, flags, save, m, cases):
    rd = lambda f: json.loads(f.read_bytes())
    get = lambda *a: sp.check_output(a, text=True).strip()
    def run(*a):
        sp.run(a, check=True)
    nodes = rd(r/'source.json')
    for tag, cfg in nodes.items():
        patch = r/(tag+'.patch')
        assert get('git','-C',base,'write-tree') == cfg['from_tree']
        assert hashlib.sha256(patch.read_bytes()).hexdigest() == cfg['sha256']
        if patch.stat().st_size:
            run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree') == cfg['tree']
        run('cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4')
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        layout = base/'arch/X86/X86PrinterAccess.ld'
        extra = [helper,'-Wl,--wrap=X86_get_op_access','-Wl,--wrap=X86_option',
                 '-Wl,--wrap=X86_postprinter','-Wl,--wrap=cs_option','-Wl,--wrap=X86_scanNativeBatch','-Wl,-T,'+str(layout)]
        probes = ([r/'public-route-count.c','-Wl,--wrap=X86_decodePublicATTRecord32','-Wl,--wrap=X86_decodePublicATTRecord64']
                  if tag == 'entry' else [])
        so = w/(tag+'.so')
        run('clang','-shared','-fPIC','-I',base/'include',r/'bridge.c',*probes,'-Wl,--whole-archive',
            lib,'-Wl,--no-whole-archive',*extra,'-lm','-o',so)
        assert any(line.endswith(' cs_disasm_iter') for line in get('nm','-D','--defined-only',so).splitlines())
        obj = w/'scan-decoder.o'
        obj.write_bytes(sp.check_output(['ar','p',lib,'X86DisassemblerDecoder.c.o']))
        save('public-scan-object-'+tag,dict(sha256=hashlib.sha256(obj.read_bytes()).hexdigest()))
        obj.unlink()
        if tag=='entry':
            test = w/'legacy-oracle'
            run('clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/'legacy-oracle.cpp','-ldl','-o',test)
            result = [int(n) for n in get(test,w/'base.so',so).split()]
            assert len(result)==4 and result[0] >= result[1] > 1000000 and min(result[2:]) > 0, result
            save('public-records',dict(total=result[0],accepted=result[1],direct_i386=result[2],direct_amd64=result[3]))
    save('complete',dict(complete=True,source=nodes))
