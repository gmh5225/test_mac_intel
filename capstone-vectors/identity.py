"""Compare the built release libraries and normal score executables before and after the GFNI change."""
import hashlib,json,platform,subprocess as sp
def collect(r,w,src,build,lib,iced,flags,save,manifest,cases):
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    def git(*a):return sp.check_output(['git','-C',src,*a],text=True).strip()
    def out(exe,e,mode,n,f,idx,bits):return list(map(int,sp.check_output([exe,e,str(mode),str(n),f,idx,bits],text=True).split()))[2:]
    meta=json.loads((r/'correct.json').read_bytes());host=platform.machine();ref=json.loads((r/'base-images.json').read_bytes())[host];runner=w/'runner'
    assert git('write-tree')==json.loads((r/'tree.json').read_bytes())['tree']
    assert sha(lib)==ref['archive'] and sha(runner)==ref['score_program']
    patch=r/'correct.patch';assert sha(patch)==meta['sha256'];sp.run(['git','-C',src,'apply','--index',patch],check=True);assert git('write-tree')==meta['tree']
    sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    corrected=w/'runner-verified';sp.run(['clang++',w/'driver.o',lib,iced,*flags,'-o',corrected],check=True)
    assert sha(lib)==ref['archive'] and sha(corrected)==ref['score_program']
    rows={}
    for k,(mode,f,idx,bits)in cases.items():
        for engine in ('capstone','private','iced')+(('fast',) if mode else ()):
            key=k+'/'+engine;rec=out(runner,engine,mode,1,f,idx,bits)
            assert rec[0]>0 and rec==out(corrected,engine,mode,1,f,idx,bits)
            rows[key]=rec
    assert len(rows)==99
    save('complete',dict(complete=True,source=meta,host=host,archive=sha(lib),runner=sha(corrected),iced_archive=sha(iced),records=rows))

