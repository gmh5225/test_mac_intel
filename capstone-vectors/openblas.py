"""Prepare verified OpenBLAS instruction extents. The libraries are never loaded."""
from pathlib import Path
import hashlib
import io
import json
import re
import subprocess as sp
import tarfile
import tempfile

from elftools.elf.elffile import ELFFile

PACKAGES = {
    "amd64": "e3541ee2c956c64383054ba116fb6ef86bbaf40035d64e1795185029fdcf0807",
    "i386": "31d5e864d213fca48b931e2f0182b071195286812311e6e69ae8a6dd8b7ef6b7",
}
ROOT = "https://deb.debian.org/debian/pool/main/o/openblas/"
PREFIX = "libopenblas0-pthread_0.3.29+ds-3_"
TAGS = {
    "amd64": ("CORE2", "HASWELL", "SKYLAKEX"),
    "i386": ("CORE2", "NEHALEM"),
}
KERNEL = re.compile(r"(?i)[sdcz]gemm_(?:kernel|small_kernel)_[A-Z0-9_]+")


def digest(payload):
    return hashlib.sha256(payload).hexdigest()


def prepare(w, frozen=None):
    reports = {}
    cases = {}
    for arch, package_hash in PACKAGES.items():
        url = ROOT + PREFIX + arch + ".deb"
        path = w/(arch+'.deb')
        sp.run(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','90',url,'-o',path],check=True)
        assert digest(path.read_bytes())==package_hash
        member, = (m for m in sp.check_output(['ar','t',path],text=True).splitlines() if m.startswith('data.tar'))
        payload=sp.check_output(['ar','p',path,member])
        path.unlink()
        with tarfile.open(fileobj=io.BytesIO(payload),mode='r:*') as package:
            file, = (m for m in package.getmembers() if m.isfile() and '/openblas-pthread/' in m.name
                     and m.name.endswith('.so') and '/libopenblas' in m.name)
            image=package.extractfile(file).read()
        elf=ELFFile(io.BytesIO(image))
        code=elf.get_section_by_name('.text')
        table=elf.get_section_by_name('.dynsym')
        index=elf.get_section_index('.text')
        text=code.data()
        address=code['sh_addr']
        width=str(elf.elfclass)
        assert width==('64' if arch=='amd64' else '32')
        for tag in TAGS[arch]:
            matches=[]
            for s in table.iter_symbols():
                if (s['st_info']['type']=='STT_FUNC' and s['st_shndx']==index and s['st_size']
                    and KERNEL.fullmatch(s.name) and s.name.endswith('_'+tag)):
                    begin=s['st_value']-address
                    assert begin>=0 and begin+s['st_size']<=len(text)
                    matches.append((begin,s['st_size'],s.name))
            rows=[]
            previous=-1
            for begin,length,name in sorted(set(matches)):
                if rows and rows[-1][0]==begin and rows[-1][1]==length:
                    continue
                assert begin>=previous,(arch,tag,name,begin,previous)
                rows.append((begin,length,name))
                previous=begin+length
            if not rows:
                actual=sorted({s.name.rsplit('_',1)[-1] for s in table.iter_symbols() if KERNEL.fullmatch(s.name)})
                if frozen is not None:
                    raise ValueError((arch,tag,'missing dynamic kernel symbols',actual))
                print(arch,tag,'available',actual)
                continue
            key='openblas-'+arch+'-'+tag.lower()
            blob=w/(key+'.text')
            extents=w/(key+'.tsv')
            buf=bytearray()
            ranges=[]
            for begin,length,name in rows:
                ranges.append((len(buf),length,address+begin))
                buf.extend(text[begin:begin+length])
            blob.write_bytes(buf)
            extents.write_text(''.join(f'{a} {b} {c}\n' for a,b,c in ranges))
            reports[key]=dict(package=package_hash,binary=digest(image),text=digest(buf),
                              extents=digest(extents.read_bytes()),bytes=len(buf),names=[n for _,_,n in rows])
            cases[key]=(blob,extents,width)
    if frozen is not None:
        assert reports==frozen
    return cases,reports


if __name__=='__main__':
    p=Path(__file__).resolve().parent
    with tempfile.TemporaryDirectory(dir=p,prefix='openblas-') as temp:
        _,metadata=prepare(Path(temp))
        for key, case in sorted(metadata.items()):
            print(key,case['bytes'],len(case['names']))
    assert not Path(temp).exists()
    (p/'inputs.json').write_text(json.dumps(metadata,indent=2)+'\n')
