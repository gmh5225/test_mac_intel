from pathlib import Path
import hashlib,io,json,math,os,random,shlex,shutil,statistics,subprocess as sp,sys
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary,elf_text

def fetch(r,w):
    rows=json.loads((r/'bolt-training.json').read_text())
    packages={}
    for row in rows:
        h=row['package_sha256']
        if h not in packages:
            file=w/(h+'.deb')
            sp.run(['curl','-fsSL','--retry','3','--max-time','120',row['url'],'-o',file],check=True)
            assert hashlib.sha256(file.read_bytes()).hexdigest()==h
            packages[h]=file
        data=deb_binary(packages[h],row.get('command',''),row.get('member'))
        elf=ELFFile(io.BytesIO(data));text=elf_text(data);section=elf.get_section_by_name('.text')
        expected={'i386':('EM_386',32),'amd64':('EM_X86_64',64),'arm':('EM_ARM',32),
                  'arm64':('EM_AARCH64',64),'riscv64':('EM_RISCV',64),
                  'mips64el':('EM_MIPS',64),'ppc64el':('EM_PPC64',64)}
        arch=row['arch'];assert (elf['e_machine'],elf.elfclass)==expected[arch] and elf.little_endian
        if arch=='riscv64':assert elf['e_flags']&1
        assert section.data()==text
        digest=hashlib.sha256(text).hexdigest()
        assert row.get('text_sha256',digest)==digest
        row.update(text_sha256=digest,bytes=len(text),address=section['sh_addr'],binary_sha256=hashlib.sha256(data).hexdigest())
        (w/(row['name']+'.text')).write_bytes(text)
        (w/(row['name']+'.ranges')).write_text('0 %d %d\n'%(len(text),section['sh_addr']))
    assert len({r['text_sha256']for r in rows})==len(rows)
    for file in packages.values():file.unlink()
    return rows

