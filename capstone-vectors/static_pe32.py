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
def extend(w,cases,pair,get,expected,comparison='score-records',baseline='score-base'):
    import json
    digest=lambda val:hashlib.sha256(val).hexdigest()
    pkg=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',URL]);assert digest(pkg)==PACKAGE
    rows={}
    with zipfile.ZipFile(io.BytesIO(pkg)) as pack:
        for label,(member,sha,length,text_sha) in FILES.items():
            blob=pack.read(member);assert digest(blob)==sha
            pe=struct.unpack_from('<I',blob,0x3c)[0];o=pe+24
            arch,n,_,_,_,opt,_=struct.unpack_from('<HHIIIHH',blob,pe+4);assert arch==0x14c and blob[pe:pe+4]==b'PE'+bytes(2)
            s,=[s for s in range(o+opt,o+opt+40*n,40) if blob[s:s+8].rstrip(bytes(1))==b'.text']
            v,rva,rs,off=struct.unpack_from('<4I',blob,s+8);ip=struct.unpack_from('<I',blob,o+28)[0]+rva;text=blob[off:off+min(v,rs)]
            assert len(text)==length and digest(text)==text_sha
            raw=w/(label+'.bin');raw.write_bytes(text);ix=w/(label+'.txt');ix.write_text(f'0 {length} {ip}'+chr(10));assert digest(ix.read_bytes())==expected[label]['index_sha256']
            proof={}
            for style in range(8):
                data=list(map(int,get(w/'pe32-real-full',*pair,raw,ix,'32',str(style)).split()))
                assert data==expected[label]['full_section_records'][str(style%4)] and data[2]==length
                proof[str(style)]=data
            a=get(w/baseline,'audit','0','1',raw,ix,'32');assert a==get(w/comparison,'audit','0','1',raw,ix,'32');r=list(map(int,a.split()));assert r[1]==r[5]==length and r[3]==r[4]
            for mode in range(3):cases[label+'/'+str(mode)]=(mode,raw,ix,'32')
            rows[label]=dict(length=length,idx=digest(ix.read_bytes()),audit=r,proof=proof)
    return rows
