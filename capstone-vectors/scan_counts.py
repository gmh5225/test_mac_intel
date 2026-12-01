"""Build an instrumented companion without using it for any throughput measurement."""
from instrument import instrument
import hashlib,subprocess as sp
def measure(root,work,source,build,archive,stage,cases,save,domain=False):
    original=hashlib.sha256(archive.read_bytes()).digest();path=source/'arch/X86/X86DisassemblerDecoder.c';text=path.read_text()
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    try:
        path.write_text(instrument(text,stage));rebuild()
        if domain:
            lib=work/('scan-count-'+stage+'.so')
            sp.run(['clang','-shared','-fPIC','-I',source/'include',root/'export.c','-Wl,--whole-archive',archive,'-Wl,--no-whole-archive','-lm','-o',lib],check=True)
            if stage!='base':
                vals=list(map(int,sp.check_output([work/'guard-scan',work/'scan-count-base.so',lib],text=True).split()))
                assert vals[0]>10000000 and vals[-1]>0
                save('domain-scan-'+stage,vals)
            return
        exe=work/'scan-probe'
        sp.run(['clang','-O2','-I',source/'include',root/'probe.c',archive,'-lm','-o',exe],check=True)
        rows={k:list(map(int,sp.check_output([exe,f,i,b,str(m)],text=True).split())) for k,(m,f,i,b)in cases.items()}
        assert len(rows)==27
        save('scan-calls-'+stage,rows)
    finally:
        path.write_text(text)
        relative=str(path.relative_to(source))
        def git(*args):return sp.check_output(['git','-C',source,*args],text=True).strip()
        assert git('hash-object',relative)==git('rev-parse',':'+relative)
        git('update-index','--refresh')
        rebuild()
        assert hashlib.sha256(archive.read_bytes()).digest()==original
