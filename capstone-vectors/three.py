import hashlib
import json
import shlex
import os
import random
import shutil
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
        begin = code.index('#define CS_DECODE_OUTPUT_MISS writeATT64OutputMiss')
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
        programs={}
        wrapped = ['-Wl,--wrap=X86_decodePublicIterFull'] if tag=='entry' else []
        for kind, private, use_wrapped in (('raw-archive',False,False),('public-only',False,True),
                                            ('with-private',True,True)):
            exe=w/(kind+'-'+tag)
            opts=['-DLINK_PRIVATE'] if private else []
            deps=[*extra,*wrapped] if use_wrapped else []
            sp.run(['clang','-O2','-I',base/'include',*opts,r/'link-client.c',lib,*flags,*deps,'-lm','-o',exe],
                   check=True)
            symbols=get('nm','-nS','--defined-only',exe)
            names={parts[-1]:[int(value,16) for value in parts[:2]]
                   for parts in (line.split() for line in symbols.splitlines()) if len(parts)==4}
            present={n:n in names and names[n]!=names.get('cs_decode_full_insn')
                     for n in ('X86_decodeATTRecord32','X86_decodeATTRecord64')}
            assert all(v==(private and tag=='entry') for v in present.values()),(kind,tag,present)
            sections={}
            for line in get('objdump','-h',exe).splitlines():
                c=line.split()
                if len(c)>6 and c[0].isdigit():
                    sections[c[1]]=[int(c[3],16),int(c[2],16)]
            selected=('cs_disasm_iter','ARM_getInstruction','AArch64_getInstruction','RISCV_getInstruction',
                      'RISCV_add_cs_detail_0','Mips_getInstruction','PPC_getInstruction')
            aliases=(names.get('X86_decodePublicIterFull'),names.get('cs_decode_full_insn'))
            assert tag=='base' or aliases[0]==aliases[1] and aliases[0],(kind,aliases)
            core_payload={}
            for section in ('.text','.rodata','.data.rel.ro'):
                output_path=w/'section.bin'
                sp.run(['objcopy','--dump-section',section+'='+str(output_path),exe],check=True)
                core_payload[section]=hashlib.sha256(output_path.read_bytes()).hexdigest()
                output_path.unlink()
            programs[kind]=dict(present=present, output=get(exe), sections=sections, digests=core_payload,
                                symbols={k:v for k,v in names.items() if k in selected},
                                iter=get('objdump','-dr','--disassemble=cs_disasm_iter',exe))
        save('link-'+tag,programs)
        if tag=='entry':
            original=ref
            assert all(programs[k]['output']==original[k]['output'] for k in programs)
        else:
            ref=programs
        ordinary=w/('ordinary-'+tag)
        sp.run(['clang++','-O3','-std=c++17','-I',base/'include',r/'only.cpp',lib,*flags,'-lm','-o',ordinary],
               check=True)
        # The raw consumer can export the weak aliases at the canonical address.
        ents={line.split()[-1]:line.split()[0] for line in get('nm','--defined-only',ordinary).splitlines() if len(line.split())==3}
        assert all(ents.get(name,ents['cs_decode_full_insn'])==ents['cs_decode_full_insn']
                   for name in ('X86_decodeATTRecord32','X86_decodeATTRecord64'))
        shutil.copy2(ordinary,w/(ordinary.name+'-copy'))
        obj = w/'route.o'
        sp.run([*command[:command.index('-o')],'-I',base/'arch/X86','-DX86_disasmIterATT64=X86_debugATT64',' -DX86_decodeATTRecord64=X86_debugDecodeATT64'.lstrip(),
                '-c',debug,'-o',obj],cwd=compile_cmd['directory'],check=True)
        so = w/(tag+'.so')
        route_link = ([r/'public-route-count.c','-Wl,--wrap=X86_decodeATTRecord32','-Wl,--wrap=X86_decodeATTRecord64']
                      if tag == 'entry' else [])
        sp.run(['clang','-shared','-fPIC','-I',base/'include',r/'bridge.c',*route_link,'-Wl,--whole-archive',
                lib,'-Wl,--no-whole-archive',*extra,*wrapped,'-lm','-o',so],check=True)
        names = get('nm','--defined-only',so)
        assert (' __wrap_X86_decodePublicIterFull' in names) == (tag=='entry')
        if tag=='entry':
            test = w/'legacy-oracle'
            sp.run(['clang++','-O2','-std=c++17','-I',base/'include','-I',r,r/'legacy-oracle.cpp',
                    '-ldl','-o',test],check=True)
            checked = list(map(int,get(test,w/'base.so',so).split()))
            assert len(checked)==2 and checked[0]>=checked[1]>1000000
            save('legacy-oracle',checked)
            generator = w/'generator'
            sp.run(['clang++','-O2','-std=c++17','-I',base/'include',base/'suite/synctools/x86_simple_output.cpp',
                    lib,'-lm','-o',generator],check=True)
            assert get(generator,'--att64-output') == (base/'arch/X86/X86GenATT64Output.inc').read_text().strip()
            save('generated-plan',dict(equal=True))
        exe = w/'census'
        sp.run(['clang++','-O2','-std=c++17','-I',base/'include',r/'census.cpp',obj,lib,*flags,*extra,*wrapped,'-o',exe],check=True)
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
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    scores={}
    labels=('base','base-copy','entry','entry-copy')
    for name in ('putty-complete','libmvec-amd64','putty-32-0.85','jpeg-avx2-i386'):
        _,data,spans,bits=cases[name+'/0']
        for detail in (0,1):
            def read_one(label,n):
                result=list(map(int,get(w/('ordinary-'+label),data,spans,bits,str(detail),str(n)).split()))
                assert len(result)==5
                return result
            once={label:read_one(label,1) for label in labels}
            assert len({tuple(v[2:]) for v in once.values()})==1
            want=once['base'][2:]
            reps=max(1,round(8e6/once['base'][0]))
            blocks=[]
            rng=random.Random(name+str(detail)+os.environ['GITHUB_RUN_ID'])
            order=list(labels)
            for _ in range(15):
                rng.shuffle(order)
                block={k:[0,0] for k in labels}
                for k in order+order[::-1]:
                    result=read_one(k,reps)
                    assert result[2:]==want and min(result[:2])>0
                    for i in range(2): block[k][i]+=result[i]
                blocks.append(block)
            scores[name+'/'+str(detail)]=dict(blocks=blocks,reps=reps,records=want)
    save('ordinary-public-timing',scores)
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
