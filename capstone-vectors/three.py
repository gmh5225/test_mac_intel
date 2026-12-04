from pathlib import Path
import hashlib,json,platform,subprocess as sp
from costs import collect
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    ref=rd(r/'qualified-images.json')['x86_64']['base']
    tree=rd(r/'tree.json')
    assert platform.machine()=='x86_64' and sp.check_output(['git','-C',base,'write-tree'],text=True).strip()==tree['tree']==ref['tree']
    assert sha(lib)==ref['archive']
    exe=w/'score-base'
    sp.run(['clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe],check=True)
    assert sha(exe)==ref['score']
    inputs={}
    for name in ('libmvec-amd64','openssl-ifma','jpeg-avx2-i386','putty-32-0.85'):
        _,raw,idx,bits=cases[name+'/1']
        inputs[name]=dict(bits=bits,index=sha(idx),text=sha(raw),extents=len(idx.read_text().splitlines()))
    save('inputs',inputs)
    runs=collect(r,w,save,cases)
    save('complete',dict(complete=True,source=tree,iced=m['iced_revision'],profile_count=len(runs),images=ref,inputs=inputs))
