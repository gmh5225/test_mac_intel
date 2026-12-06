from elftools.elf.elffile import ELFFile

def load(path):
    with path.open("rb") as f:
        elf=ELFFile(f)
        ctrl,=elf.get_section_by_name(".symtab").get_symbol_by_name("X86_att_public_width_experiment")
        sec=elf.get_section(ctrl["st_shndx"])
        assert ctrl["st_size"]==1
        offset=ctrl["st_value"]-sec["sh_addr"]
        bit=sec.data()[offset]
        physical={}
        for s in elf.iter_sections():
            if s["sh_flags"]&2 and s.name not in (".note.gnu.build-id",):
                data=s.data() if s["sh_type"]!="SHT_NOBITS" else b""
                if s.name==sec.name:
                    data=data[:offset]+b"\0"+data[offset+1:]
                physical[s.name]=(s["sh_addr"],s["sh_size"],s["sh_flags"],data)
        entry=ctrl["st_value"]
        return bit,entry,physical

def compare(before,after,active):
    assert active
    x,src,a=load(before); y,dst,b=load(after)
    assert [x,y]==[0,1] and src==dst
    bad=sorted(k for k in a.keys()|b.keys() if a.get(k)!=b.get(k))
    assert not bad, bad
    return dict(identical_loaded_sections_except_control=True, control_address=src)

