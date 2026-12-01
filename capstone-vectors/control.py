"""Ask the linker to resolve only the selected continuation to the generic implementation."""
import io,struct
from elftools.elf.elffile import ELFFile
def retarget(source,isa):
    ef=ELFFile(io.BytesIO(source))
    assert ef.elfclass==64 and ef.little_endian and ef['e_type']=='ET_REL'
    sym=ef.get_section_by_name('.symtab')
    def unique(name):
        row,=[(i,s)for i,s in enumerate(sym.iter_symbols()) if s.name==name and s['st_info']['type']=='STT_FUNC' and isinstance(s['st_shndx'],int)]
        return row
    _,caller=unique('decodeScanResultFallback')
    _,on=unique('decodeVex2OrGenericScan')
    off_index,off=unique('decodeScanResultGeneric')
    assert off['st_shndx']==caller['st_shndx']!=on['st_shndx']
    ci=caller['st_shndx'];low=caller['st_value'];high=low+caller['st_size']
    sign,kind,num={'x86_64':(-4,4,1),'aarch64':(0,282,2)}[isa]
    new=bytearray(source);rows=[];touched=set()
    for section in ef.iter_sections():
        if section['sh_type']!='SHT_RELA' or section['sh_info']!=ci:continue
        assert section['sh_entsize']==24 and ef.get_section(section['sh_link']).name=='.symtab'
        for i,rel in enumerate(section.iter_relocations()):
            old=sym.get_symbol(rel['r_info_sym'])
            if not low<=rel['r_offset']<high or old['st_shndx']!=on['st_shndx']:continue
            assert old['st_value']+rel['r_addend']==on['st_value']+sign
            assert rel['r_info_type']==kind
            pos=section['sh_offset']+i*24
            offset,info,addend=struct.unpack_from('<QQq',source,pos)
            assert offset==rel['r_offset'] and info==rel['r_info'] and addend==rel['r_addend']
            struct.pack_into('<Qq',new,pos+8,(off_index<<32)|kind,sign)
            touched.update(range(pos+8,pos+24))
            rows.append(dict(offset_in_caller=offset-low,kind=kind,old_symbol=old.name,old_addend=addend,new_symbol=off.name,new_addend=sign))
    assert len(rows)==num and new!=source
    assert all(i in touched for i,(x,y) in enumerate(zip(source,new))if x!=y)
    return bytes(new),dict(isa=isa,branch_count=num,relocations=rows,caller=caller.name,old_target=on.name,new_target=off.name)

