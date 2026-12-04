from struct import pack_into
from elftools.elf.elffile import ELFFile

def extend_text(source, target, extra):
    with source.open('rb') as stream:
        elf = ELFFile(stream)
        assert elf.elfclass == 64 and elf.little_endian
        assert elf.header.e_type == 'ET_REL' and elf.header.e_phnum == 0
        idx = elf.get_section_index('.text')
        section = elf.get_section(idx)
        contents = section.data()
        alignment = max(1, section['sh_addralign'])
        location = elf.header.e_shoff + idx * elf.header.e_shentsize
    data = bytearray(source.read_bytes())
    data.extend(bytes(-len(data) % alignment))
    offset = len(data)
    data.extend(contents)
    data.extend(extra)
    pack_into('<QQ', data, location + 24, offset, len(contents) + len(extra))
    target.write_bytes(data)
    with source.open('rb') as lhs, target.open('rb') as rhs:
        before, after = ELFFile(lhs), ELFFile(rhs)
        assert before.header == after.header and before.num_sections() == after.num_sections()
        for i, (a, b) in enumerate(zip(before.iter_sections(), after.iter_sections())):
            if i == idx:
                assert b.data() == a.data() + extra
                assert all(a[k] == b[k] for k in a.header if k not in ('sh_offset', 'sh_size'))
            else:
                assert a.header == b.header and a.data() == b.data(), a.name
        rel = before.get_section_by_name('.rela.text')
        assert rel is not None and rel.num_relocations() > 0
        return rel.num_relocations()
