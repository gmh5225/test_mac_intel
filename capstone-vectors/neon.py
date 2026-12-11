from pathlib import Path
from bisect import bisect_right
import hashlib,io,json,re,tarfile,urllib.request
from elftools.elf.elffile import ELFFile
p=Path(__file__).resolve().parent
url='https://packages.debian.org/trixie/armhf/libjpeg62-turbo-dev/download'
package='https://deb.debian.org/debian/pool/main/libj/libjpeg-turbo/libjpeg62-turbo-dev_2.1.5-4_armhf.deb'
def fetch(u):return urllib.request.urlopen(u,timeout=35).read()
def sha(b):return hashlib.sha256(b).hexdigest()
def archive(b):
    assert b.startswith(b'!<arch>\n');pos=8;names=b''
    while pos<len(b):
        h=b[pos:pos+60];assert h[58:]==b'\x60\n'
        n=int(h[48:58]);name=h[:16].decode().rstrip();data=b[pos+60:pos+60+n];assert len(data)==n;pos+=60+n+(n&1)
        if name=='//':names=data;continue
        if name=='/':continue
        if re.fullmatch(r'/\d+',name):name=names[int(name[1:]):].split(b'/\n',1)[0].decode()
        else:name=name.rstrip('/')
        yield name,data
def collect():
    expected=json.loads((p/'neon-input.json').read_bytes());assert package==expected['package']
    deb=fetch(package);assert sha(deb)==expected['package_sha256'];members=dict(archive(deb));name,=[k for k in members if k.startswith('data.tar.')]
    with tarfile.open(fileobj=io.BytesIO(members[name])) as t:
        lib,=[m for m in t if m.name.endswith('/libjpeg.a')];a=t.extractfile(lib).read()
    out={'a':bytearray(),'t':bytearray()};meta={'a':[],'t':[]}
    for obj,b in archive(a):
        if not b.startswith(b'\x7fELF'):continue
        e=ELFFile(io.BytesIO(b));assert e['e_machine']=='EM_ARM'
        table=e.get_section_by_name('.symtab');assert table
        mapping={}
        for sym in table.iter_symbols():
            ix=sym['st_shndx'];kind=sym.name.split('.')[0]
            if isinstance(ix,int) and kind in ('$a','$t','$d'):
                mapping.setdefault(ix,[]).append((sym['st_value']&~1,kind[1:]))
        for rows in mapping.values():rows.sort()
        for sym in table.iter_symbols():
            if sym['st_info']['type']!='STT_FUNC' or not sym['st_size'] or 'neon' not in sym.name.lower():continue
            ix=sym['st_shndx'];section=e.get_section(ix);start=sym['st_value']&~1;end=start+sym['st_size'];text=section.data()
            assert len(text)>=end and section['sh_flags']&4
            marks=mapping[ix];positions=[off for off,_ in marks];first=bisect_right(positions,start)-1;assert first>=0
            declared='t' if sym['st_value']&1 else 'a';assert marks[first][1]==declared
            for j in range(first,len(marks)):
                off,kind=marks[j]
                if off>=end:break
                lo=max(start,off);hi=min(end,positions[j+1] if j+1<len(positions) else end)
                if kind=='d' or lo>=hi:continue
                assert (hi-lo)%(4 if kind=='a' else 2)==0
                data=text[lo:hi];meta[kind].append(dict(object=obj,symbol=sym.name,offset=len(out[kind]),bytes=len(data),sha256=sha(data)));out[kind].extend(data)
    assert sum(len(x) for x in meta.values())>4
    result=dict(complete=True,package=package,checksum_source=url,package_sha256=sha(deb),archive_sha256=sha(a),code={k:dict(bytes=len(b),sha256=sha(b),regions=meta[k]) for k,b in out.items()})
    if (p/'neon-input.json').exists():assert json.loads((p/'neon-input.json').read_bytes())==result
    (p/'neon-input.json').write_text(json.dumps(result,indent=2)+'\n')
    return {k:bytes(b) for k,b in out.items()}
if __name__=='__main__':
    data=collect();print({k:len(b) for k,b in data.items()})

