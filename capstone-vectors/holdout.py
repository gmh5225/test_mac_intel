import hashlib,io,struct,subprocess as sp,zipfile
from pathlib import Path
URL='https://www.python.org/ftp/python/3.12.8/python-3.12.8-embed-win32.zip'
PACKAGE='c9500db942a6d4f08248d2c47cb2800dc3737963f2ee8a4db340ae998346a380'
FILES={
    'cpython-pe32':('python312.dll','4a9f35b5c403b755fafacfe04dc9dd965df02d17710dade9a7b105af6aa75f3e',2722896,'88d757d7432b643c3d0c9a52f5695335500ba394565dce65d6aa8e71da07d18c'),
    'sqlite-pe32':('sqlite3.dll','e3c4fd609ab58be644f2fed45ac468790d549710fc5c430db787328fdedcb16d',1107980,'9dc5f3eefa12f41c1c1e99835e6647e110d893fc93ebb83debb091f7196ee7d1'),
    'bzip2-pe32':('_bz2.pyd','1526dafa789fb3217c964f26dc4bd6db58d3cbc9039943f8ce84f6a9e81a831c',51463,'a29d7b965a537faa1a1e97013dca91ddc469fcbe988bfcd72cccf56a23cfc95b'),
    'lzma-pe32':('_lzma.pyd','286baa9939bdd5b906c042fb1b3ff23f60b70f02c5c535de1714798291a4c614',90395,'76b39dff1f0f51c1976ebc81149ad6b2edf325559e119649ddc7d4cbcd06e2a2'),
}
def extend(r,w,clang,ice_lib,flags,module,env,get,run,source_pair,cases,save):
    digest=lambda value:hashlib.sha256(value).hexdigest()
    agreement=w/'holdout-agreement'
    run(*clang,r/'holdout.cpp',w/'module-base',ice_lib,*flags,'-o',agreement)
    pkg=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',URL])
    assert digest(pkg)==PACKAGE
    receipt={}
    with zipfile.ZipFile(io.BytesIO(pkg)) as pack:
        for label,(name,sha,length,text_sha) in FILES.items():
            binary=pack.read(name);assert digest(binary)==sha
            p=struct.unpack_from('<I',binary,0x3c)[0];o=p+24
            machine,count,_,_,_,opt,_=struct.unpack_from('<HHIIIHH',binary,p+4)
            assert binary[p:p+4]==b'PE\0\0' and machine==0x14c and struct.unpack_from('<H',binary,o)[0]==0x10b
            s,=[s for s in range(o+opt,o+opt+count*40,40) if binary[s:s+8].rstrip(b'\0')==b'.text']
            vs,rva,rs,offset=struct.unpack_from('<4I',binary,s+8)
            ip=struct.unpack_from('<I',binary,o+28)[0]+rva;data=binary[offset:offset+min(vs,rs)]
            assert len(data)==length and digest(data)==text_sha
            raw=w/(label+'.text');raw.write_bytes(data);whole=w/(label+'-full.idx');whole.write_text(f'0 {length} {ip}\n')
            module.select('base');index=get(agreement,raw,str(ip),env=env)+'\n'
            module.select('records');assert index==get(agreement,raw,str(ip),env=env)+'\n'
            spans=[list(map(int,line.split())) for line in index.splitlines()]
            assert all(a>=0 and n>0 and a+n<=length and pc==ip+a for a,n,pc in spans)
            assert all(a+n<b for (a,n,_),(b,_,_) in zip(spans,spans[1:]))
            covered=sum(n for _,n,_ in spans);assert 0<covered<=length
            ix=w/(label+'-common.idx');ix.write_text(index)
            proof={}
            for style in range(8):
                rv=list(map(int,get(w/'real-full',*source_pair,raw,whole,'32',str(style),env=env).split()))
                assert len(rv)==5 and rv[0]>0 and rv[2]==length
                proof[str(style)]=rv
            for mode in (0,1,2):cases[label+'/'+str(mode)]=(mode,raw,ix,'32')
            receipt[label]=dict(file=name,binary_sha256=sha,text_sha256=text_sha,bytes=length,eligible_bytes=covered,excluded_bytes=length-covered,ranges=len(spans),index_sha256=digest(index.encode()),full_section_records=proof)
    save('pe32-holdouts',dict(package_sha256=PACKAGE,source=URL,panels=receipt))
    return receipt
