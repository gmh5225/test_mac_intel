from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib
import json
import os
import subprocess as sp

p=Path(__file__).resolve().parent
src=p.parent/'source'
out=p.parent/'evidence'
out.mkdir(exist_ok=True)
get=lambda *a:sp.check_output(a,text=True).strip()
run=lambda *a:sp.run(a,check=True)
load=lambda f:json.loads(f.read_bytes())
save=lambda n,d:(out/(n+'.json')).write_text(json.dumps(d,indent=2)+'\n')
stage=load(p/'source.json')
assert get('git','-C',src,'rev-parse','HEAD')==stage['base']['commit']
with TemporaryDirectory(dir=os.environ['RUNNER_TEMP']) as folder:
    work=Path(folder)
    build=work/'build'
    opts=['-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++',
          '-DCMAKE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON',
          '-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCMAKE_POSITION_INDEPENDENT_CODE=ON',
          '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF',
          '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF']
    opts.extend(f'-DCAPSTONE_{a}_SUPPORT=ON' for a in ('ARM','AARCH64','MIPS','PPC','RISCV','X86'))
    run('cmake','-S',src,'-B',build,'-G','Ninja',*opts)
    members={}
    for tag,source in stage.items():
        if tag=='entry':
            patch=p/'entry.patch'
            assert hashlib.sha256(patch.read_bytes()).hexdigest()==source['sha256']
            run('git','-C',src,'apply','--index',patch)
        assert get('git','-C',src,'write-tree')==source['tree']
        run('cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4')
        lib,=build.rglob('libcapstone.a')
        helper,=build.rglob('libcapstone_x86_printer_access.a')
        target=work/(tag+'.so')
        route=src/'arch/X86/X86PrinterAccess.ld'
        run('clang','-shared','-fPIC','-I',src/'include',p/'bridge.c',
             '-Wl,--whole-archive',lib,'-Wl,--no-whole-archive',helper,
             '-Wl,--wrap=cs_option','-Wl,--wrap=X86_get_op_access','-Wl,--wrap=X86_option',
             '-Wl,--wrap=X86_postprinter','-Wl,--wrap=X86_scanNativeBatch','-Wl,-T,'+str(route),'-lm','-o',target)
        symbols=get('nm','--defined-only',target)
        assert all(' '+s in symbols for s in ('__wrap_cs_option','ARM_getInstructionDetail','nd_probe_option'))
        members[tag]=hashlib.sha256(sp.check_output(['ar','p',helper,'ARMDetailInit.c.o'])).hexdigest()
    test=work/'test'
    run('clang++','-O2','-std=c++17','-I',src/'include',p/'compare.cpp','-ldl','-o',test)
    result=get(test,work/'base.so',work/'entry.so')
    assert result=='equal ARM public records, cursor and errors for 2621440 inputs' and len(set(members.values()))==2
    save('records',dict(source=stage,comparisons=2621440,result=result,active_objects=members))
    removed=sum(x.stat().st_size for x in work.rglob('*') if x.is_file())
assert not work.exists()
save('cleanup',dict(removed=True,bytes=removed))
