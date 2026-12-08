from elftools.elf.elffile import ELFFile


def snapshot(path):
    with path.open("rb") as f:
        elf = ELFFile(f)
        sections = {s.name:(s["sh_addr"],s.data()) for s in elf.iter_sections() if s["sh_flags"]&2}
        owners = [s for s in elf.get_section_by_name(".symtab").iter_symbols()
                  if s.name=="X86_decodeATT32Record" and s["st_size"]]
        symbol = None
        if owners:
            owner, = owners
            symbol = [owner["st_value"],owner["st_size"],elf.get_section(owner["st_shndx"]).name]
        return sections,symbol


def proof(before,after):
    a,original = snapshot(before)
    b,updated = snapshot(after)
    assert a.keys()==b.keys()
    geometry = all(x==b[k][0] and len(body)==len(b[k][1]) for k,(x,body) in a.items())
    changes = sorted(k for k,(x,v) in a.items() if x!=b[k][0] or v!=b[k][1])
    trivial = {".note.gnu.build-id",".eh_frame",".eh_frame_hdr"}
    owner_section = ".cs_x86_operand_access_text"
    exactly_inside = False
    mask = bytes([255]*16 + [0]*16)
    if original and updated and original[0]==updated[0] and original[2]==updated[2]==owner_section:
        origin,first = a[owner_section]
        second = b[owner_section][1]
        begin,size = original[0]-origin,original[1]
        delta = updated[1]-size
        mask_offset = begin + size - len(mask)
        exactly_inside = (first[:begin]==second[:begin] and first[begin+size:]==second[begin+size:]
                          and 0<updated[1]<size and delta <= -len(mask)
                          and second[mask_offset:mask_offset+len(mask)]==mask)
    elif not original and not updated:
        exactly_inside = not (set(changes)-trivial)
    result = dict(original=original,updated=updated,geometry=geometry,changes=changes,
                  exact=exactly_inside and set(changes)<=(trivial|{owner_section}))
    return result
