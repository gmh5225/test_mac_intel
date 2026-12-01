"""Confirm which *real private iterator* records stop reaching the generic decoder."""
from pathlib import Path
import hashlib,subprocess as sp
def measure(r,w,src,build,lib,stage,cases,save,domain=False):
    def run(*args):return sp.check_output(args,text=True).strip()
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    def sha():return hashlib.sha256(lib.read_bytes()).hexdigest()
    before=sha()
    cs=src/'cs.c';writer=src/'arch/X86/X86VexSibTransfer.h'
    originals={p:p.read_text() for p in (cs,writer)}
    try:
        s=originals[cs];a=s.index('/* Keep the full decoder');b=s.index('\tMCInst mci;',a)
        cs.write_text(s[:a]+'unsigned long long probe_counts[4];\n'+s[a:b]+'''	++probe_counts[0];
	const unsigned probe_prefix = size && code[0] == 0xc5 ? 2 : 3;
	if (size >= probe_prefix + 3 && (code[0] & 0xfe) == 0xc4 &&
	    (probe_prefix == 2 || (code[1] & 31) == 1) &&
	    code[probe_prefix + 1] < 0xc0 && (code[probe_prefix + 1] & 7) == 4)
		++probe_counts[1];
'''+s[b:])
        if stage!='base':
            s=originals[writer];mark='\tconst struct VexSibTransfer *row = &vex_sib_transfers[form];';assert s.count(mark)==1
            writer.write_text(s.replace(mark,'\textern unsigned long long probe_counts[4];\n\t++probe_counts[2];\n'+mark))
        rebuild()
        exe=w/'count-indexed-transfers'
        run('clang','-O2','-I',src/'include',r/'probe.c',lib,'-lm','-o',exe)
        records={k:list(map(int,run(exe,f,index,bits,str(mode)).split())) for k,(mode,f,index,bits)in cases.items()}
        assert len(records)==27 and all(z[4]<=z[3] for z in records.values())
        save('transfer-records-'+stage,{'records':records})
        if domain:
            shared=w/('instrumented-transfers-'+stage+'.so')
            run('clang','-shared','-fPIC','-I',src/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',shared)
            if stage!='base':
                z=list(map(int,run(w/'transfer-domain',w/'instrumented-transfers-base.so',shared).split()))
                assert z[0]>13000000 and z[0]>z[1]>z[2]>0
                save('transfer-domain-'+stage,z)
    finally:
        for p,original in originals.items():
            p.write_text(original);rel=str(p.relative_to(src))
            assert run('git','-C',src,'hash-object',rel)==run('git','-C',src,'rev-parse',':'+rel)
        run('git','-C',src,'update-index','--refresh');rebuild();assert sha()==before

