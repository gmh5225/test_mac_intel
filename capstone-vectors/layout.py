from elftools.elf.elffile import ELFFile
import hashlib
from pathlib import Path

wanted=('.cs_x86_i386_text','.cs_x86_i386_rodata')
def geometry(path,offsets):
    result={}
    with Path(path).open('rb') as stream:
        elf=ELFFile(stream);syms=elf.get_section_by_name('.symtab')
        for name,shift in zip(wanted,offsets):
            i=elf.get_section_index(name);s=elf.get_section(i)
            body=s.data()
            symbols=[(z.name,z['st_value'],z['st_size']) for z in syms.iter_symbols()
                     if z['st_shndx']==i and z['st_size'] and z.name]
            assert symbols and len(body)>shift and (shift==0 or body[:shift]==bytes(shift)),(name,shift)
            result[name]=dict(start=s['sh_addr'],length=len(body),align=s['sh_addralign'],
                              sha=hashlib.sha256(body[shift:]).hexdigest(),symbols=symbols)
    return result

def verify(controls,tags):
    for tag,(text,data) in tags.items():
        baseline=controls['base'];current=controls[tag]
        for name,offset in zip(wanted,(text,data)):
            # The link resolves references into other sections. Only the pre-link
            # code and data are expected to be byte-identical after the prefix.
            obj=current['member'][name];ref=baseline['member'][name]
            assert obj['length']==ref['length']+offset and obj['sha']==ref['sha'],(tag,name)
            for image in ('member','client'):
                a=current[image][name];b=baseline[image][name]
                assert a['align']==b['align'] and len(a['symbols'])==len(b['symbols'])
                old={k:(v,n)for k,v,n in b['symbols']}
                for sym,value,size in a['symbols']:
                    base,length=old[sym]
                    assert size==length and value-base==offset,(tag,image,name,sym,value-base,offset)

