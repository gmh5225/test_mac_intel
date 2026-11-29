"""Record unambiguous ELF section identities and compare the exact generated selector, including duplicate section names."""
from io import BytesIO
from elftools.elf.elffile import ELFFile
import hashlib
def digest(x):return hashlib.sha256(x).hexdigest()
def snapshot(obj):
    elf=ELFFile(BytesIO(obj.read_bytes()));ranges={};symbols=elf.get_section_by_name('.symtab')
    for s in symbols.iter_symbols():
        if s.name=='vex_pair_opcodes' and s['st_info']['type']=='STT_OBJECT':
            ranges[s['st_shndx']]=(s['st_value'],s['st_size'])
    assert len(ranges)==1
    sections=[]
    for index,s in enumerate(elf.iter_sections()):
        if not (s['sh_flags']&2 or s['sh_type'] in ('SHT_RELA','SHT_REL')):continue
        raw=s.data();addr=s['sh_addr'];selector=None
        if index in ranges:
            start,size=ranges[index];off=start-addr;assert size==512 and 0<=off<=len(raw)-size
            selector=raw[off:off+size].hex();raw=raw[:off]+bytes(size)+raw[off+size:]
        sections.append(dict(index=index,name=s.name,size=s['sh_size'],flags=s['sh_flags'],type=s['sh_type'],align=s['sh_addralign'],entry_size=s['sh_entsize'],hash_except_selector=digest(raw),selector=selector))
    return sections
def difference(a,b,want):
    assert len(a)==len(b)
    changes=[]
    for x,y in zip(a,b):
        xx={k:v for k,v in x.items()if k!='selector'};yy={k:v for k,v in y.items()if k!='selector'}
        assert xx==yy,(xx,yy)
        if x['selector']!=y['selector']:
            assert x['selector'] and y['selector'] and x['name']=='.cs_x86_vex_immediate_rodata'
            u,v=bytes.fromhex(x['selector']),bytes.fromhex(y['selector'])
            assert digest(u)==want['control'] and digest(v)==want['pairs']
            changes.extend(i for i,(l,r)in enumerate(zip(u,v)) if l!=r)
    assert changes==want['offsets']
    return changes

