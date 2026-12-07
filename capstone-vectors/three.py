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
            assert len(checked)==3 and checked[0]>=checked[1]>=checked[2]>0, checked
            save('legacy-oracle',checked)
            for path in (w/'raw-base.so',raw):
                symbols={words[-1]:words[0] for line in get('nm','--defined-only',path).splitlines()
                         if (words:=line.split()) and len(words)==3}
                assert symbols['X86_decodeATT32VectorMiss']==symbols['cs_decode_full_insn']
            raw_checked=list(map(int,get(test,w/'raw-base.so',raw,'raw').split()))
            assert raw_checked[:2]==checked[:2],raw_checked
            save('raw-whole-archive',dict(total=raw_checked[0],accepted=raw_checked[1],direct=raw_checked[2]))
    generator=w/'generator'
    run('clang++','-O2','-std=c++17','-I',base/'include',base/'suite/synctools/x86_vector_output.cpp',
        lib,'-lm','-o',generator)
    for opt,table in (('att32-plain-memory','ATT32PlainMemoryRows'),
                      ('att32-mmx','ATT32MMXRows'),
                      ('intel32-word-shuffle','Intel32WordShuffleRows'),
                      ('intel32-scalar','Intel32ScalarRows'),('intel32-mmx','Intel32MMXRows'),
                      ('att32-legacy','ATT32LegacyRows'),('att32-legacy-memory','ATT32LegacyMemoryRows')):
        assert sp.check_output([generator,'--'+opt]) == (base/('arch/X86/X86Gen'+table+'.inc')).read_bytes()
    save('generated-plan',dict(equal=True))
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
