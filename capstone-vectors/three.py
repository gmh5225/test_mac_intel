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
        extra += ['-Wl,--wrap=X86_decodeRegisterFallback32','-Wl,--wrap=X86_decodeATT32VectorMiss','-Wl,--wrap=cs_option']
        extra+=['-Wl,--wrap=X86_getInstructionAfterExtensions']
        so = w/(tag+'.so')
        sp.run(['clang','-shared','-fPIC','-I',base/'include',r/'bridge.c','-Wl,--whole-archive',
                lib,'-Wl,--no-whole-archive',*extra,'-Wl,--wrap=cs_decode_full_insn','-Wl,--wrap=X86_get_insn_id','-lm','-o',so],check=True)
        raw=w/('raw-'+tag+'.so')
        sp.run(['clang','-shared','-fPIC','-Wl,-z,defs','-I',base/'include',r/'bridge.c',
                '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-Wl,--wrap=cs_decode_full_insn',
                '-lm','-o',raw],check=True)
        for binary in (so, raw):
            names = [row.split()[-1] for row in get('nm', binary).splitlines() if row.split()]
            assert names.count('X86_Intel_printInstructionPrechecked') == 1
        if tag=='entry':
            # The unit binaries use the exact archive and link script under test.
            opts=[*flags,*extra,'-Wl,--wrap=X86_get_insn_id','-lm']
            for unit in ('detail_option','x86_simple_output','x86_encoding_accuracy','x86_relative_jump','x86_scan_batch','x86_reg_access'):
                run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-I',base/'include','-I',base/'tests/unit/include',base/'tests/unit'/(unit+'.c'),lib,*opts,'-o',w/unit)
                run(w/unit)
                save('unit-'+unit,dict(passed=True))
            run('clang++','-std=c++17','-O2','-I',base/'include',base/'suite/synctools/x86_simple_output.cpp',lib,*opts,'-o',w/'generator')
            for option,filename in [([],'X86GenSimpleOutput.inc'),(['--legacy16'],'X86GenLegacy16.inc'),(['--legacy-packed-memory'],'X86GenLegacyPackedMemory.inc'),(['--vex64-packed-memory'],'X86GenVex64PackedMemory.inc')]:
                data=sp.check_output([w/'generator',*option])
                assert data==(base/'arch/X86'/filename).read_bytes()
                save(filename,dict(sha=hashlib.sha256(data).hexdigest()))
            run('python3','-B',base/'suite/synctools/x86_operand_specializations.py','--check')
            run('clang++','-std=c++17','-O2','-I',base/'include',base/'suite/synctools/x86_vector_output.cpp',lib,*opts,'-o',w/'vgen')
            complete_output=sp.check_output([w/'vgen'])
            assert complete_output==(base/'arch/X86/X86GenVectorOutput.inc').read_bytes()
            save('X86GenVectorOutput.inc',dict(sha=hashlib.sha256(complete_output).hexdigest()))
            for option,filename in [('evex-scan','X86GenEvexScan.inc'),('plain-evex-registers','X86GenPlainEvexRegisterOutput.inc'),('att-vex-transfers','X86GenATTVexTransfers.inc'),('evex-shifts','X86GenEvexShiftOutput.inc'),('legacy-register-immediates','X86GenLegacyRegisterImmediates.inc'),('intel32-plain','X86GenIntel32PlainRows.inc'),('intel32-legacy','X86GenIntel32LegacyRows.inc'),('att32-plain','X86GenATT32PlainRows.inc'),('att-vex-permute','X86GenATTVexPermute.inc'), ('vex-base-memory','X86GenVexBaseMemory.inc'),('vex-sib-transfers','X86GenVexSibTransfers.inc')]:
                data=sp.check_output([w/'vgen','--'+option])
                assert data==(base/'arch/X86'/filename).read_bytes()
                save(filename,dict(sha=hashlib.sha256(data).hexdigest()))
    exact = {}
    for group_name in ('shifts','transitions','edges'):
        test = w/group_name
        run('clang++','-O2','-std=c++17','-Werror=return-type','-I',base/'include','-I',r,r/(group_name+'.cpp'),
            '-ldl','-o',test)
        exact[group_name] = [list(map(int,get(test,w/(label+'base.so'),w/(label+'entry.so')).split()))
                             for label in ('','raw-') if group_name!='i386-vmovd' or label=='']
    save('records',exact)
    save('complete',dict(complete=True,variants=rd(r/'source.json'),reports=['base','entry']))
