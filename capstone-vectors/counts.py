"""Count completed canonical VEX reads, separately from every timing image."""
import hashlib,json,subprocess as sp
from counters import instrument
def measure(r,w,src,build,lib,stage,cases,save):
    get=lambda *args:sp.check_output(args,text=True)
    inc=src/'arch/X86/X86GenVexFullOperands.inc';orig=inc.read_text()if stage!='base' else None
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    before=hashlib.sha256(lib.read_bytes()).hexdigest()
    try:
        if orig is not None:inc.write_text(instrument(orig));rebuild()
        exe=w/'ymm-census'
        sp.run(['clang','-std=c11','-O2','-I',src/'include',r/'probe.c',lib,'-o',exe],check=True)
        result={}
        for key,(mode,f,ix,bits)in cases.items():
            row=list(map(int,get(exe,f,ix,bits,str(mode)).split()))
            assert len(row)==7 and sum(row[3:])<=row[0] and row[6]==0,row
            if mode==0 or stage=='base':assert not any(row[3:])
            result[key]=row
        save('ymm-census-'+stage,result)
    finally:
        if orig is not None:
            inc.write_text(orig);get('git','-C',src,'update-index','--refresh');rebuild()
        assert hashlib.sha256(lib.read_bytes()).hexdigest()==before

