from elftools.elf.elffile import ELFFile
import hashlib
import struct

OLD = 'X86_get_op_access'
NEW = '__wrap_X86_get_op_access'
SECTIONS = {'.cs_x86_operand_access_text', '.cs_x86_operand_access_rodata'}

def read(path):
    with path.open('rb') as file:
        elf = ELFFile(file)
        allocated = {section.name: (
            [section['sh_addr'], section['sh_size'], section['sh_flags']],
            section.data() if section['sh_type'] != 'SHT_NOBITS' else b'',
        ) for section in elf.iter_sections() if section['sh_flags'] & 2}
        symbols = {}
        for symbol in elf.get_section_by_name('.symtab').iter_symbols():
            if symbol.name in (OLD, NEW):
                symbols[symbol.name] = symbol['st_value']
        loads = [[segment['p_vaddr'], segment['p_memsz'], segment['p_flags']]
                 for segment in elf.iter_segments() if segment['p_type'] == 'PT_LOAD']
    assert all(flags & 3 != 3 for _, _, flags in loads)
    return allocated, symbols, loads

def compare(before, after, active):
    a, sa, _ = read(before)
    b, sb, loads = read(after)
    if not active:
        assert before.read_bytes() == after.read_bytes() and NEW not in sb
        return {'exact': True, 'sections': len(a)}
    assert b.keys() - a.keys() == SECTIONS and NEW in sb and OLD in sb and OLD in sa
    for name in SECTIONS:
        address, size, flags = b[name][0]
        segflag, = {f for v, n, f in loads if v <= address and address + size <= v + n}
        assert segflag == (5 if name.endswith('_text') else 4), (name, loads)
    moved = {}
    bytes_changed = {}
    routes = []
    for name, (meta, raw) in a.items():
        if name not in b or meta != b[name][0]:
            moved[name] = [meta, b.get(name, [None])[0]]
            continue
        out = b[name][1]
        if raw == out:
            continue
        changed = {offset for offset, (left, right) in enumerate(zip(raw, out)) if left != right}
        permitted = set()
        if meta[2] & 4:
            for first in sorted({offset - shift for offset in changed for shift in range(1, 5)
                                 if offset >= shift}):
                if first + 5 > len(raw) or raw[first] != out[first] or raw[first] not in (0xe8, 0xe9):
                    continue
                def target(image):
                    return meta[0] + first + 5 + struct.unpack_from('<i', image, first + 1)[0]
                if target(raw) == sa[OLD] and target(out) == sb[NEW]:
                    routes.append([name, meta[0] + first])
                    permitted.update(range(first + 1, first + 5))
        if changed - permitted:
            bytes_changed[name] = len(changed - permitted)
    assert routes, (before, sa, sb, moved, bytes_changed)
    same_text_layout = all(k not in moved and k not in bytes_changed
                           for k in a if a[k][0][2] & 4)
    hot = [k for k in a if k == '.rodata' or k.startswith('.cs_') or a[k][0][2] & 4]
    return dict(exact=False, sections=len(a), same_text_layout=same_text_layout,
                hot_sections_identical_without_access_calls=all(k not in moved and k not in bytes_changed for k in hot),
                moves=moved, other_changed_bytes=bytes_changed, accesses=routes,
                targets=[sa[OLD], sb[NEW]], loads=loads,
                baseline=hashlib.sha256(before.read_bytes()).hexdigest())

