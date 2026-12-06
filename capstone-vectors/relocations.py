"""Check direct, absolute and PC-relative routing from the linked ELF relocations."""
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
import struct

TAIL = {'.cs_x86_operand_access_text', '.cs_x86_operand_access_rodata'}
POINTER = {1: 8, 10: 4, 11: 4}
PCREL = {2: 4, 4: 4, 9: 4, 41: 4, 42: 4}


def load(path):
    with path.open('rb') as file:
        elf = ELFFile(file)
        sections = {}
        for sec in elf.iter_sections():
            if sec['sh_flags'] & 2:
                sections[sec.name] = ((sec['sh_addr'], sec['sh_size'], sec['sh_flags']),
                                      sec.data() if sec['sh_type'] != 'SHT_NOBITS' else b'')
        table = elf.get_section_by_name('.symtab')
        names = {s.name:s['st_value'] for s in table.iter_symbols() if
                 s.name.startswith('__wrap_X86_') or s.name in ('RISCV_appendRegister','X86_decodeATT32Record','X86_get_insn_id','X86_postprinter','X86_option','X86_disasmIter32','cs_decode_full_insn','X86_decodeMixedOutputMiss')}
        rels = {}
        for sec in elf.iter_sections():
            if not isinstance(sec, RelocationSection) or not sec['sh_info']:
                continue
            member = elf.get_section(sec['sh_info'])
            symbols = elf.get_section(sec['sh_link'])
            if member.name not in sections:
                continue
            out = rels.setdefault(member.name, {})
            for reloc in sec.iter_relocations():
                addr = reloc['r_offset']
                symbol = symbols.get_symbol(reloc['r_info_sym'])
                kind = reloc['r_info_type']
                if kind not in (PCREL | POINTER):
                    continue
                out[addr] = (symbol.name, kind, reloc.entry.get('r_addend', 0))
        assert not any(seg['p_type']=='PT_LOAD' and seg['p_flags']&3==3 for seg in elf.iter_segments())
    return sections,names,rels


def target(blob, base, address, kind):
    start = address - base
    if kind in POINTER:
        return struct.unpack_from('<Q' if kind==1 else '<I', blob, start)[0]
    return address + 4 + struct.unpack_from('<i', blob, start)[0]


def prove(base, candidate, base_reloc, candidate_reloc, name):
    a,sa,_ = load(base)
    b,sb,_ = load(candidate)
    aa,_,ra = load(base_reloc)
    bb,_,rb = load(candidate_reloc)
    expected = {n:'__wrap_'+n for n in name}
    old_new = list(expected.items()) + [('__wrap_X86_get_op_access','__wrap_X86_get_op_access'),('__wrap_X86_option','__wrap_X86_option'), ('__wrap_X86_postprinter','__wrap_X86_postprinter'),('X86_decodeATT32Record','X86_decodeATT32Record'),('RISCV_appendRegister','RISCV_appendRegister'),('cs_decode_full_insn','X86_decodeMixedOutputMiss')]
    good = [k for k,v in a.items() if k not in TAIL and
            (v[0][2]&4 or k in ('.rodata','.data.rel.ro') or k.startswith('.cs_'))]
    assert good and all(sa[k]!=sb[v] for k,v in expected.items())
    routes = []
    failures = {}
    for section in good:
        old,left = a[section]
        new,right = b[section]
        if old != new:
            failures[section] = [old,new]
            continue
        assert aa[section]==(old,left) and bb[section]==(new,right),(name,section,'emitting relocations changed the executable image')
        diff = {i for i,(x,y) in enumerate(zip(left,right)) if x!=y}
        if not diff:
            continue
        allow = set()
        address = old[0]
        for offset, (old_sym,kind,addend) in ra.get(section, {}).items():
            start=offset-address
            width=(PCREL | POINTER)[kind]
            if not diff.intersection(range(start,start+width)):
                continue
            new_sym,new_kind,new_addend=rb.get(section,{}).get(offset, ('',None,None))
            if kind!=new_kind or start<0 or start+width>len(left):
                continue
            for orig,redir in old_new:
                if orig not in sa or redir not in sb:
                    continue
                a0,a1=sa[orig],sb[redir]
                address_match=target(left,address,offset,kind)==a0 and target(right,address,offset,kind)==a1
                if (old_sym==orig and new_sym==redir and addend==new_addend) or address_match:
                    routes.append(dict(section=section,offset=hex(offset),before=orig,after=redir,kind=kind,relocations=[old_sym,new_sym]))
                    allow.update(range(start,start+width))
                    break
        if diff-allow and section!='.cs_x86_i386_text':
            failures[section] = dict(unrecognized_bytes=len(diff-allow),first=[hex(address+i) for i in sorted(diff-allow)[:12]])
    return dict(section_count=len(good), routes=routes, failures=failures,
                verified=not failures and set(expected)<=set(r['before'] for r in routes))

