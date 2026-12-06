from relocations import prove

def compare(before,after,active):
    if not active:
        assert before.read_bytes()==after.read_bytes()
        return dict(exact=True)
    result=prove(before,after,before.with_name(before.name+'-reloc'),after.with_name(after.name+'-reloc'),
                 ('X86_option','X86_postprinter'))
    return dict(exact=False, accesses=result['routes'], hot_sections_identical_without_access_calls=result['verified'],
                unrecognized=result['failures'], sections=result['section_count'])
