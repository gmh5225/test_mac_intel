import hashlib,io,json,struct,subprocess as sp,zipfile
from static_pe32 import URL,PACKAGE,FILES

def add_sqlite(r,w,cases):
    digest=lambda b:hashlib.sha256(b).hexdigest()
    member,binary_hash,size,text_hash=FILES['sqlite-pe32']
    package=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',URL])
    assert digest(package)==PACKAGE
    with zipfile.ZipFile(io.BytesIO(package)) as arch:binary=arch.read(member)
    assert digest(binary)==binary_hash
    pe=struct.unpack_from('<I',binary,60)[0]; opt=pe+24
    arch,count,_,_,_,sz,_=struct.unpack_from('<HHIIIHH',binary,pe+4);assert arch==0x14c
    section,=[i for i in range(opt+sz,opt+sz+40*count,40) if binary[i:i+8].rstrip(bytes(1))==b'.text']
    vs,rva,raw,off=struct.unpack_from('<4I',binary,section+8)
    data=binary[off:off+min(vs,raw)];assert len(data)==size and digest(data)==text_hash
    text=w/'sqlite-pe32.bin';text.write_bytes(data);index=w/'sqlite-pe32.txt'
    va=struct.unpack_from('<I',binary,opt+28)[0]+rva;index.write_text(f'0 {size} {va}\n')
    assert digest(index.read_bytes())==json.loads((r/'published-panels.json').read_bytes())['sqlite-pe32']['index_sha256']
    cases['sqlite-pe32/2']=(2,text,index,'32')
