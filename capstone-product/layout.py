from elftools.elf.elffile import ELFFile
import struct

SECTIONS={'.cs_x86_operand_access_text','.cs_x86_operand_access_rodata'}
NAMES={'X86_option','__wrap_X86_option','__wrap_X86_get_op_access'}

def read(path):
    with path.open('rb') as file:
        elf=ELFFile(file)
        sections={s.name:([s['sh_addr'],s['sh_size'],s['sh_flags']],
                          s.data() if s['sh_type']!='SHT_NOBITS' else b'')
                  for s in elf.iter_sections() if s['sh_flags'] & 2}
        symbols={s.name:s['st_value'] for s in elf.get_section_by_name('.symtab').iter_symbols() if s.name in NAMES}
        loads=[(s['p_vaddr'],s['p_memsz'],s['p_flags']) for s in elf.iter_segments() if s['p_type']=='PT_LOAD']
        assert all(f&3!=3 for _,_,f in loads)
    return sections,symbols,loads

def compare(before,after,active):
    sections,old,old_loads=read(before)
    out,new,loads=read(after)
    if not active:
        assert before.read_bytes()==after.read_bytes()
        return dict(exact=True,sections=len(sections))
    assert 'X86_option' in old and '__wrap_X86_option' in new
    assert all(k in sections and k in out for k in SECTIONS)
    page_end=lambda loads:(max(addr+size for addr,size,_ in loads)+4095)&~4095
    same_load_end=page_end(old_loads)==page_end(loads)
    moves={}
    other={}
    routes=[]
    immutable=[k for k,v in sections.items() if k not in SECTIONS and
               (k=='.rodata' or k.startswith('.cs_') or v[0][2]&4)]
    for name,(meta,raw) in sections.items():
        if name in SECTIONS:continue
        if name not in out or meta!=out[name][0]:
            moves[name]=[meta,out.get(name,[None])[0]]
            continue
        candidate=out[name][1]
        if raw==candidate:continue
        diff={i for i,(a,b) in enumerate(zip(raw,candidate)) if a!=b}
        permitted=set()
        if meta[2]&4:
            for start in {i-j for i in diff for j in range(4) if i>=j}:
                if start+4>len(raw) or start<1:continue
                if raw[start-1] in (0xe8,0xe9) and raw[start-1]==candidate[start-1]:
                    pass
                elif start>=3 and raw[start-3:start]==candidate[start-3:start] and (
                    raw[start-3]&0xf8==0x48 and raw[start-2]==0x8d and raw[start-1]&0xc7==5):
                    pass
                else:continue
                t0=meta[0]+start+4+struct.unpack_from('<i',raw,start)[0]
                t1=meta[0]+start+4+struct.unpack_from('<i',candidate,start)[0]
                if any(t0==old[k] and t1==new[next_key] for k,next_key in (
                    ('X86_option','__wrap_X86_option'),
                    ('__wrap_X86_get_op_access','__wrap_X86_get_op_access'))):
                    routes.append([name,meta[0]+start])
                    permitted.update(range(start,start+4))
        if not (meta[2]&4):
            for start in {i-j for i in diff for j in range(8) if i>=j}:
                if start+8<=len(raw) and struct.unpack_from('<Q',raw,start)[0]==old['X86_option'] and (
                        struct.unpack_from('<Q',candidate,start)[0]==new['__wrap_X86_option']):
                    routes.append([name,meta[0]+start])
                    permitted.update(range(start,start+8))
        if diff-permitted:other[name]=len(diff-permitted)
    return dict(exact=False,same_load_end=same_load_end,hot_sections_identical_without_access_calls=same_load_end and all(k not in moves and k not in other for k in immutable),
                moves=moves,other_changed_bytes=other,accesses=routes,
                targets=[old['X86_option'],new['__wrap_X86_option']],loads=loads)

