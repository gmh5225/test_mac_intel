from elftools.elf.elffile import ELFFile
import hashlib
from relocations import prove

def load(path):
    with path.open('rb') as f:
        elf=ELFFile(f)
        seg=[(s['p_vaddr'],s['p_memsz'],s['p_flags']) for s in elf.iter_segments() if s['p_type']=='PT_LOAD']
        assert not any(flags&3==3 for _,_,flags in seg)
        sections={s.name:([s['sh_addr'],s['sh_size'],s['sh_flags']],hashlib.sha256(s.data()).hexdigest())
                  for s in elf.iter_sections() if s['sh_flags']&2 and s['sh_type']!='SHT_NOBITS'}
        return sections,seg

def compare(before,after,active):
    a,aseg=load(before)
    b,bseg=load(after)
    exact=before.read_bytes()==after.read_bytes()
    if not active:
        assert exact
    diff={k:(a.get(k),b.get(k)) for k in a.keys()|b.keys() if a.get(k)!=b.get(k)}
    end=lambda seg:(max(a+n for a,n,_ in seg)+4095)&~4095
    moved={k:v for k,v in diff.items() if not all(v) or v[0][0]!=v[1][0]}
    routing=prove(before,after,before.with_name(before.name+'-reloc'),after.with_name(after.name+'-reloc'),
                  ('SStream_concat0',)) if active else {}
    return dict(exact=exact,routing=routing,load_end=[end(aseg),end(bseg)],changed=diff,moved=moved)
