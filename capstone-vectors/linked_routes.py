"""Compare loaded sections and direct lookup targets in two links of the same archive."""
import hashlib,struct
from elftools.elf.elffile import ELFFile

def sections(path):
    with path.open('rb') as f:
        elf=ELFFile(f);result={}
        for sec in elf.iter_sections():
            if not sec['sh_flags']&2:continue
            data=b'' if sec['sh_type']=='SHT_NOBITS' else sec.data()
            result[sec.name]=((sec['sh_addr'],sec['sh_size'],sec['sh_flags'],sec['sh_type']),data)
        syms={s.name:s['st_value'] for s in elf.get_section_by_name('.symtab').iter_symbols() if s.name in ('X86_get_op_access','X86_get_printer_op_access')}
    return result,syms

def compare(w,stem,active):
    a,sa=sections(w/(stem+'-entry'));b,sb=sections(w/(stem+'-records'))
    assert sa==sb and a.keys()==b.keys(),(stem,sa,sb)
    route=[];changes={};notes=[]
    for name,(meta,before) in a.items():
        newmeta,after=b[name];assert meta==newmeta,(stem,name,meta,newmeta)
        if before==after:continue
        if name=='.note.gnu.build-id':notes.append(name);continue
        assert active and meta[2]&4,(stem,name,'changed non-code bytes')
        changed={i for i,(left,right) in enumerate(zip(before,after)) if left!=right}
        permitted=set()
        for i in sorted({j-k for j in changed for k in range(1,5) if j>=k}):
            if i+5>len(before) or before[i]!=after[i] or before[i] not in (0xe8,0xe9):continue
            dest=lambda data:meta[0]+i+5+struct.unpack_from('<i',data,i+1)[0]
            if dest(before)==sa['X86_get_op_access'] and dest(after)==sa['X86_get_printer_op_access']:
                permitted.update(range(i+1,i+5));route.append([name,meta[0]+i])
        assert changed<=permitted,(stem,name,sorted(changed-permitted)[:12])
        changes[name]=len(changed)
    assert bool(route)==active,(stem,route)
    return dict(sections=len(a),targets=sa,changed_bytes=changes,lookup_transfers=route,build_id_sections=notes)

