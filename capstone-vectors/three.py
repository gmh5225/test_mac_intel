import hashlib
import json
import shlex
import subprocess as sp

from pathlib import Path


def group(r, w, base, build, lib, ice_lib, flags, save, m, cases):
    rd = lambda f: json.loads(f.read_bytes())
    get = lambda *a: sp.check_output(a, text=True).strip()
    path = 'arch/X86/X86ATTPlainEvexOutput.c'
    for tag, cfg in rd(r/'source.json').items():
        patch = r/(tag+'.patch')
        assert get('git','-C',base,'write-tree') == cfg['from_tree']
        assert hashlib.sha256(patch.read_bytes()).hexdigest() == cfg['sha256']
        if patch.stat().st_size:
            sp.run(['git','-C',base,'apply','--index',patch],check=True)
        assert get('git','-C',base,'write-tree') == cfg['tree']
        sp.run(['cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4'],check=True)
        compile_cmd, = [c for c in rd(build/'compile_commands.json') if c['file'].endswith(path)]
        command = shlex.split(compile_cmd['command'])
        debug = w/'route.c'
        code = (base/path).read_text()
        begin = code.index('#define CS_DECODE_TRY_OUTPUT tryATT64Output')
        code = code[:begin]+'''bool X86_probeATT64Output(csh handle, const uint8_t *code, size_t size,
                          cs_insn *record, uint16_t *length)
{
    return size && tryATT64Output((cs_struct *)(uintptr_t)handle, code, size, record, length);
}
'''+code[begin:]
        debug.write_text(code)
        layout = base/'arch/X86/X86PrinterAccess.ld'
        helper, = build.rglob('libcapstone_x86_printer_access.a')
        extra = [helper,'-Wl,--wrap=X86_get_op_access','-Wl,--wrap=X86_option',
                 '-Wl,--wrap=X86_postprinter','-Wl,--wrap=X86_scanNativeBatch','-Wl,-T,'+str(layout)]
        extra += ['-Wl,--wrap=X86_decodeRegisterFallback32','-Wl,--wrap=X86_decodeATT32VectorMiss']
        obj = w/'route.o'
        sp.run([*command[:command.index('-o')],'-I',base/'arch/X86','-DX86_disasmIterATT64=X86_debugATT64',
                '-c',debug,'-o',obj],cwd=compile_cmd['directory'],check=True)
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
            raw_checked=list(map(int,get(test,w/'raw-base.so',raw).split()))
            assert raw_checked[:2]==checked[:2],raw_checked
            save('raw-whole-archive',dict(total=raw_checked[0],accepted=raw_checked[1],direct=raw_checked[2]))
            generator = w/'generator'
            sp.run(['clang++','-O2','-std=c++17','-I',base/'include',base/'suite/synctools/x86_simple_output.cpp',
                    lib,'-lm','-o',generator],check=True)
            assert get(generator,'--att64-output') == (base/'arch/X86/X86GenATT64Output.inc').read_text().strip()
            vector_generator = w/'vector-generator'
            sp.run(['clang++','-O2','-std=c++17','-I',base/'include',base/'suite/synctools/x86_vector_output.cpp',
                    lib,'-lm','-o',vector_generator],check=True)
            assert get(vector_generator,'--att32-legacy') == (base/'arch/X86/X86GenATT32LegacyRows.inc').read_text().strip()
            for kind in ('Plain','Legacy','Scalar'):
                assert get(vector_generator,'--intel32-'+kind.lower()) == (base/('arch/X86/X86GenIntel32'+kind+'Rows.inc')).read_text().strip()
            assert get(vector_generator,'--att32-plain') == (base/'arch/X86/X86GenATT32PlainRows.inc').read_text().strip()
            for dialect, label in (('intel','Intel'),('att','ATT')):
                for mode in ('Plain','Legacy'):
                    assert get(vector_generator,'--'+dialect+'32-'+mode.lower()+'-memory') == (
                        base/('arch/X86/X86Gen'+label+'32'+mode+'MemoryRows.inc')).read_text().strip()
            save('generated-plan',dict(equal=True))
        exe = w/'census'
        sp.run(['clang++','-O2','-std=c++17','-I',base/'include',r/'census.cpp',obj,lib,*flags,*extra,'-o',exe],check=True)
        output = {}
        for name in ('putty-complete','libmvec-amd64','openssl-expanded'):
            _, binary, spans, width = cases[name+'/0']
            assert width=='64'
            totals = {}
            for line in get(exe,binary,spans).splitlines():
                cells = line.split('\t')
                if cells[0]=='invalid':
                    totals['invalid'] = int(cells[1])
                    continue
                family, mnemonic, total, hit = cells
                totals.setdefault(family,{})[mnemonic] = (int(total),int(hit))
            output[name] = totals
        save('fallback-census-'+tag,output)
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
