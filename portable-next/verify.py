from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,tempfile
from relocations import prove

p=Path(__file__).resolve().parent
source=p.parent/'source'
evidence=p.parent/'evidence'
evidence.mkdir(exist_ok=True)
spec=json.loads((p/'source.json').read_text())
git=lambda *a:sp.check_output(['git','-C',source,*a],text=True).strip()
save=lambda n,v:(evidence/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
def run(*a):sp.run(a,check=True)
assert platform.machine()=='x86_64'
assert git('rev-parse','HEAD')==spec['checkout']

with tempfile.TemporaryDirectory() as directory:
    w=Path(directory)
    b=w/'build'
    result={}
    run('cmake','-S',source,'-B',b,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release',
        '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF',
        '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++',
        *['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in ('ARM','AARCH64','MIPS','PPC','X86','RISCV')])
    lib=b/'libcapstone.a'
    helper=b/'libcapstone_x86_printer_access.a'
    script=source/'arch/X86/X86PrinterAccess.ld'
    obj=w/'driver.o'
    run('clang','-std=c11','-O2','-I',source/'include','-c',p/'driver.c','-o',obj)
    for tag,q in spec['variants'].items():
        git('read-tree','--reset','-u',spec['checkout'])
        pfile=p/(tag+'.patch')
        assert hashlib.sha256(pfile.read_bytes()).hexdigest()==q['sha256']
        if pfile.stat().st_size:run('git','-C',source,'apply','--index',pfile)
        assert git('write-tree')==q['tree']
        run('cmake','--build',b,'--parallel','4','--target','capstone_static','capstone_x86_printer_access')
        digest=hashlib.sha256(lib.read_bytes()).hexdigest()
        if tag=='base':baseline=digest
        assert digest==baseline
        for route in ('api','whole'):
            for reloc in ('-plain','-reloc'):
                name=route+'-'+tag+reloc
                libs=[lib] if route=='api' else ['-Wl,--whole-archive',lib,'-Wl,--no-whole-archive']
                flags=['-Wl,--wrap=X86_get_op_access','-Wl,-T,'+str(script)]
                if q['wrap']:flags+=['-Wl,--wrap='+q['wrap']]
                if reloc=='-reloc':flags+=['-Wl,--emit-relocs']
                run('clang','-no-pie',obj,*libs,helper,*flags,'-lm','-o',w/name)
                run(w/name)
            if q['wrap']:
                proof=prove(w/(route+'-base-plain'),w/(route+'-'+tag+'-plain'),
                            w/(route+'-base-reloc'),w/(route+'-'+tag+'-reloc'),q['wrap'])
                result.setdefault(tag,{})[route]=proof
                save('routes',result)
    save('complete',dict(complete=True,archive=baseline,source=spec,
        proof={k:{j:v['verified'] for j,v in a.items()} for k,a in result.items()}))
    generated=sum(f.stat().st_size for f in w.rglob('*') if f.is_file())
save('cleanup',dict(removed=not w.exists(),bytes=generated))

