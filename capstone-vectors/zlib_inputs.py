from pathlib import Path
import hashlib,io,json,struct,subprocess as sp,tarfile
from elftools.elf.elffile import ELFFile
sha=lambda b:hashlib.sha256(b).hexdigest()
urls={'mingw':'https://deb.debian.org/debian/pool/main/libz/libz-mingw-w64/libz-mingw-w64_1.3.1+dfsg-2_all.deb'}
for arch in ('amd64','i386'):
    urls[arch]='https://deb.debian.org/debian/pool/main/z/zlib/zlib1g_1.3.dfsg+really1.3.1-1+deb13u1_'+arch+'.deb'
def subjects(w):
    result={}
    for key,url in urls.items():
        f=w/(key+'.deb')
        sp.run(['curl','-fsSL','--retry','3','--max-time','90',url,'-o',f],check=True)
        package=sha(f.read_bytes())
        member,=[a for a in sp.check_output(['ar','t',f],text=True).splitlines()if a.startswith('data.tar')]
        payload=sp.check_output(['ar','p',f,member]);f.unlink()
        stream=io.BytesIO(payload)
        if member.endswith('.zst'):
            import zstandard
            stream=zstandard.ZstdDecompressor().stream_reader(stream)
        with tarfile.open(fileobj=stream,mode='r|*')as t:
            for obj in t:
                filename=Path(obj.name).name.lower()
                if not obj.isfile() or not (filename=='zlib1.dll'if key=='mingw'else filename.startswith('libz.so.1.')):continue
                if key=='mingw' and not any('/'+triplet+'/'in obj.name for triplet in ('i686-w64-mingw32','x86_64-w64-mingw32')):continue
                raw=t.extractfile(obj).read()
                if key=='mingw':
                    off=struct.unpack_from('<I',raw,60)[0];assert raw[:2]==b'MZ' and raw[off:off+4]==b'PE\0\0'
                    machine,count=struct.unpack_from('<HH',raw,off+4)
                    optional=off+24;kind=struct.unpack_from('<H',raw,optional)[0]
                    if (machine,kind)==(0x14c,0x10b):bits=32;imagebase=struct.unpack_from('<I',raw,optional+28)[0]
                    else:assert (machine,kind)==(0x8664,0x20b);bits=64;imagebase=struct.unpack_from('<Q',raw,optional+24)[0]
                    sections=optional+struct.unpack_from('<H',raw,off+20)[0]
                    pos,=[sections+i*40 for i in range(count)if raw[sections+i*40:sections+i*40+8].rstrip(b'\0')==b'.text']
                    vlen,rva,flen,fileoff=struct.unpack_from('<4I',raw,pos+8)
                    assert vlen and flen and fileoff+min(vlen,flen)<=len(raw)
                    code=raw[fileoff:fileoff+min(vlen,flen)];address=imagebase+rva;fmt='PE'
                else:
                    elf=ELFFile(io.BytesIO(raw));bits=elf.elfclass
                    assert (elf['e_machine'],bits)==(('EM_386',32) if key=='i386' else ('EM_X86_64',64))
                    sec=elf.get_section_by_name('.text');assert sec['sh_flags']&4
                    code=sec.data();address=int(sec['sh_addr']);fmt='ELF'
                name='zlib-'+fmt.lower()+str(bits);assert len(code)>32768 and name not in result
                (w/(name+'.text')).write_bytes(code)
                result[name]=dict(format=fmt,bits=bits,url=url,package_sha256=package,member=obj.name,binary_sha256=sha(raw),text_sha256=sha(code),size=len(code),address=address)
    assert set(result)=={'zlib-elf32','zlib-elf64','zlib-pe32','zlib-pe64'}
    return result
if __name__=='__main__':
    import shutil,tempfile
    r=Path(__file__).resolve().parent;w=Path(tempfile.mkdtemp(dir=r))
    try:
        p=r/'inputs-zlib.json';items=subjects(w)
        if p.exists():assert items==json.loads(p.read_bytes())
        else:p.write_text(json.dumps(items,indent=2)+'\n')
        print({n:v['size'] for n,v in items.items()})
    finally:
        total=sum(p.stat().st_size for p in w.rglob('*')if p.is_file());shutil.rmtree(w)
        (r/'inputs-cleanup.json').write_text(json.dumps(dict(removed=not w.exists(),bytes=total))+'\n')

