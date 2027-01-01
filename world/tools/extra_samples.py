"""Extract only hash-pinned public test sections. Never execute the inputs."""
from pathlib import Path
import subprocess
import hashlib, io, json, os, struct, subprocess as sp, tarfile, tempfile, zipfile, lzma
meta = json.loads(Path('tools/extra-inputs.json').read_bytes())
dest = Path('samples')
dest.mkdir(exist_ok=True)
manifest = {}
def digest(b):
    return hashlib.sha256(b).hexdigest()
def fetch(url, expected):
    assert url.startswith(('https://deb.debian.org/', 'https://snapshot.debian.org/file/', 'https://micropython.org/resources/firmware/'))
    blob = sp.check_output(['curl', '-fsSL', '--proto', '=https', '--max-filesize', '15000000',
                            '--retry', '3', '--max-time', '100', url])
    assert digest(blob) == expected, (url, digest(blob), expected)
    print(url, len(blob), expected, flush=True)
    return blob
def section(b, arch, name):
    elfclass, order, machine = {'mips64el': (2,1,8), 'sparc64': (2,2,43), 'esp32': (1,1,94)}[arch]
    assert b[:6] == b'\x7fELF' + bytes([elfclass,order]), (arch,b[:6])
    def read(fmt, at):
        return struct.unpack_from(('<' if order==1 else '>')+fmt, b, at)
    assert read('H',18)[0] == machine
    sh, ents, n, strings = (*read('Q',40),*read('HHH',58)) if elfclass==2 else (*read('I',32),*read('HHH',46))
    assert 0 < strings < n and sh+ents*n <= len(b)
    def part(k):
        off, typ, flags, addr, p, size = read('IIQQQQ' if elfclass==2 else 'IIIIII',sh+ents*k)
        return off, typ, flags, p, size
    _,_,_,ofs,names = part(strings)
    found = []
    for k in range(n):
        off, typ, flags, p, size = part(k)
        if b[ofs+off:b.index(b'\0',ofs+off,ofs+names)] != name.encode():
            continue
        assert typ == 1 and flags&4 and size>0 and p+size <= len(b)
        found.append(b[p:p+size])
    assert len(found)==1
    return found[0]
def save(arch, name, data, want):
    assert digest(data) == want and name not in manifest, (name,digest(data),want)
    manifest[name] = [arch,len(data),want]
    (dest/(name+'.text')).write_bytes(data)
    print(name,len(data),want,flush=True)
def core(arch):
    req=meta[arch]
    b=fetch(req['url'],req['package_sha256'])
    with data_tar(b) as z:
        for command,ref in sorted(req['programs'].items()):
            options=[m for m in z.getmembers() if m.isfile() and m.name.removeprefix('./') in ('bin/'+command,'usr/bin/'+command)]
            assert len(options)==1, (command,options)
            elf=z.extractfile(options[0]).read()
            if 'elf_sha256' in ref:
                assert digest(elf)==ref['elf_sha256']
            save(arch,arch+'-'+command,section(elf,arch,'.text'),ref['section_sha256'])
def firmware():
    req=meta['esp32']
    b=fetch(req['source'],req['archive_sha256'])
    with zipfile.ZipFile(io.BytesIO(b)) as z:
        item,=[i for i in z.infolist() if i.filename.endswith('.elf')]
        assert item.file_size < 80000000
        elf=z.read(item)
        assert digest(elf)==req['elf_sha256']
        for a in req['sections']:
            if a['name'] in ('.flash.text','.iram0.text'):
                save('esp32','micropython-'+a['name'].split('.')[1],section(elf,'esp32',a['name']),a['sha256'])

def ar_members(b):
    assert b[:8] == b"!<arch>\n"
    p = 8
    while p + 60 <= len(b):
        name = b[p : p + 16].decode().strip().rstrip("/")
        size = int(b[p + 48 : p + 58].decode())
        yield name, b[p + 60 : p + 60 + size]
        p += 60 + size + (size & 1)


def data_tar(b):
    for name, body in ar_members(b):
        if name.startswith("data.tar"):
            if name.endswith(".xz"):
                body = lzma.decompress(body)
            elif name.endswith(".zst"):
                body = subprocess.run(["zstd", "-dc"], input=body, stdout=subprocess.PIPE, check=True).stdout
            return tarfile.open(fileobj=io.BytesIO(body))
    raise SystemExit("no data.tar")


bootsha=digest
def generate(spec,dst):
 o=spec
 assert o['package'].startswith('https://deb.debian.org/debian/pool/main/s/syslinux/')
 assert o['package_sha256']=='2abf8dcb2bd456a4fc667f86e7d9d772de720389e3655a0e18c260e1d15f66a9'
 with tempfile.TemporaryDirectory(dir=dst)as temp:
  p=Path(temp)/'data.deb'
  sp.run(['curl','-fsSL','--max-filesize','8000000','--proto','=https','--retry','3','--max-time','100','-o',p,o['package']],check=True)
  assert bootsha(p.read_bytes())==o['package_sha256']
  blob=p.read_bytes()
  assert blob[:8]==b'!<arch>\n'
  pos=8;data=None
  while pos+60<=len(blob):
   field=blob[pos:pos+16].decode().strip().rstrip('/')
   size=int(blob[pos+48:pos+58])
   assert size>=0 and pos+60+size<=len(blob)
   if field.startswith("data.tar."):
    assert data is None
    data=blob[pos+60:pos+60+size]
   pos+=60+size+(size&1)
  assert data
  with tarfile.open(fileobj=io.BytesIO(data))as td:
   for name in ('mbr','gptmbr'):
    item=o['images'][name]; m=td.getmember(item['member'])
    assert m.size==item['bytes']==440 and m.isfile()
    b=td.extractfile(m).read();assert bootsha(b)==item['binary_sha256']
    assert item['ranges']==[[0,31,31744],[31,(63 if name=='mbr' else 151),1567]]
    stream=b[:item['end']]
    assert len(stream)==(94 if name=='mbr' else 182)
    out=dst/('syslinux-'+name+'.text')
    if out.exists():assert out.read_bytes()==stream
    else:out.write_bytes(stream)
    print(name,len(stream),bootsha(stream))
  print('retire package',p.stat().st_size)


expected={'scalar16': 'de306dfcd6a989ae3e24d022828ae8f0dd8e5ddcc6e50383cc5a1c5421582e94', 'syslinux-mbr': '076ce84733599e4a8b9d3765a0571ebd363db0720080a16b6770f1b6760f25a6', 'syslinux-gptmbr': '69085dd31635968e526a7db6791fde00f2478a0d6f884e293aebfdcfcd2f87ee'}
core('mips64el')
core('sparc64')
firmware()
generate({'package': 'https://deb.debian.org/debian/pool/main/s/syslinux/syslinux-common_6.04~git20190206.bf6db5b4+dfsg1-3.2_all.deb', 'source': 'https://deb.debian.org/debian/pool/main/s/syslinux/syslinux_6.04~git20190206.bf6db5b4+dfsg1.orig.tar.xz', 'package_sha256': '2abf8dcb2bd456a4fc667f86e7d9d772de720389e3655a0e18c260e1d15f66a9', 'source_sha256': '46169f43dabb5f6cb33a3f6fb79a61008179326756481845c0a42d429d0c5bee', 'images': {'mbr': {'member': './usr/lib/syslinux/mbr/mbr.bin', 'binary_sha256': '4746f74bc9b9d3d579c41988a4a29bb7ac932ad1c70470ea779ea161eb799b64', 'bytes': 440, 'ranges': [[0, 31, 31744], [31, 63, 1567]], 'end': 94}, 'gptmbr': {'member': './usr/lib/syslinux/mbr/gptmbr.bin', 'binary_sha256': 'd2a9081727f91f4c38494e52cdeb86ebd9009fead17a739effbad4011c581d1f', 'bytes': 440, 'ranges': [[0, 31, 31744], [31, 151, 1567]], 'end': 182}}},dest)
for key,sha in expected.items():
    save('x16',key,(dest/(key+'.text')).read_bytes(),sha)
assert len(manifest)==12
Path('evidence/extra.json').write_text(json.dumps(manifest,sort_keys=True,indent=2)+'\n')
