import hashlib
from elftools.elf.elffile import ELFFile

def sections(path):
    with path.open('rb') as f:
        elf=ELFFile(f);assert elf.little_endian
        table={}
        for sec in elf.iter_sections():
            if not sec['sh_flags']&2:continue
            table[sec.name]=((sec['sh_type'],sec['sh_addr'],sec['sh_size'],sec['sh_flags']),b'' if sec['sh_type']=='SHT_NOBITS' else sec.data())
        ro=elf.get_section_index('.rodata');start=table['.rodata'][0][1]
        symbols=sorted((s['st_value']-start,s['st_size'],s.name) for s in elf.get_section_by_name('.symtab').iter_symbols() if s['st_shndx']==ro and s['st_size']>0 and ('AsmStrs' in s.name or 'OpInfo0' in s.name))
        return table,symbols
def differences(left,right):
    try:
        return audit(left,right)
    except AssertionError as err:
        return dict(identical_executable_sections=False,diagnostic=repr(err.args)[:500])
def audit(left,right):
    a,sa=sections(left);b,sb=sections(right);assert a.keys()==b.keys() and sa==sb,(left,right)
    modified=[];notes=[]
    for key,(meta,orig) in a.items():
        m,changed=b[key];assert m==meta,(key,meta,m)
        if orig==changed:continue
        if key=='.note.gnu.build-id':notes.append(key);continue
        assert key=='.rodata',(key,'loaded code or unrelated section changed')
        keep=bytearray(changed)
        for start,n,name in sa:
            if orig[start:start+n]!=changed[start:start+n]:
                modified.append(dict(symbol=name,offset=start,bytes=n,address=meta[1]+start))
                keep[start:start+n]=orig[start:start+n]
        assert bytes(keep)==orig
    assert len(modified)==2 and {z['bytes'] for z in modified}=={16232,15297*4},(left,right,modified)
    return dict(loaded_sections=len(a),modified=modified,notes=notes,identical_executable_sections=True)

