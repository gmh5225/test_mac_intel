from elftools.elf.elffile import ELFFile
import hashlib
from pathlib import Path

wanted=('.cs_x86_i386_text','.cs_x86_i386_rodata')
def geometry(path):
    result={}
    with Path(path).open('rb') as stream:
        elf=ELFFile(stream);symtab=elf.get_section_by_name('.symtab')
        for name in wanted:
            fragments=[]
            for i,s in enumerate(elf.iter_sections()):
                if s.name!=name:continue
                symbols=sorted((z.name,z['st_value'],z['st_size']) for z in symtab.iter_symbols()
                               if z['st_shndx']==i and z['st_size'] and z.name)
                fragments.append(dict(start=s['sh_addr'],size=s['sh_size'],flags=s['sh_flags'],entry=s['sh_entsize'],align=s['sh_addralign'],sha=hashlib.sha256(s.data()).hexdigest(),symbols=symbols))
            assert fragments and any(v['symbols']for v in fragments),name
            result[name]=sorted(fragments,key=lambda v:(v['flags'],v['entry'],v['align'],v['size']))
    return result

def verify(controls,tags):
    for tag,shift in tags.items():
        a=controls[tag];b=controls['base']
        # The artificial extent belongs to the preceding EVEX section. All
        # executable instructions, relocation sites and data of the i386 member
        # are taken from verbatim identical input sections, including AM and AMS.
        assert a['member']==b['member'],tag
        for name,delta in zip(wanted,shift):
            assert len(a['client'][name])==len(b['client'][name])
            for cur,ref in zip(a['client'][name],b['client'][name]):
                expected=[[k,v+delta,n] for k,v,n in ref['symbols']]
                assert cur['start']==ref['start']+delta and cur['size']==ref['size'],(tag,name,cur['start']-ref['start'],delta)
                assert [list(v)for v in cur['symbols']]==expected,(tag,name)

