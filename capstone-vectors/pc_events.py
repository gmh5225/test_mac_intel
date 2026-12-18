"""Count retired guest PCs in the non-PIE public client's own executable segments; no function-name aliasing."""
from collections import Counter
from hashlib import sha256
from elftools.elf.elffile import ELFFile

def segments(path):
    with path.open('rb') as stream:
        elf = ELFFile(stream)
        assert elf['e_type'] == 'ET_EXEC'
        result = {s['p_vaddr']: s.data() for s in elf.iter_segments() if s['p_type']=='PT_LOAD' and s['p_flags'] & 1}
        assert result and all(result.values())
        return result

def counts(dump, code):
    pcs = Counter()
    skip=False
    positions=None
    index=None
    for line in dump.read_text(errors='replace').splitlines():
        if line.startswith('positions:'):
            positions=line.split()[1:]
            assert 'instr' in positions
        elif line.startswith('events:'):
            index=line.split()[1:].index('Ir')
        elif line.startswith(('calls=','jump=','jcnd=')):
            skip=True
        elif line and line[0].isdigit():
            if skip:
                skip=False
                continue
            assert positions and index is not None
            row=line.split()
            pc=int(row[positions.index('instr')],0)
            if any(base<=pc<base+len(image)for base,image in code.items()):
                if len(row)>len(positions)+index:
                    pcs[pc]+=int(row[len(positions)+index])
    return pcs

def fingerprint(code,first,second):
    valid={k:v-first.get(k,0) for k,v in second.items() if v>first.get(k,0)}
    missing={k:v-second.get(k,0) for k,v in first.items() if v>second.get(k,0)}
    def digest(extract):
        h=sha256()
        for k,v in sorted(valid.items()):
            h.update(k.to_bytes(8,'little'))
            h.update(v.to_bytes(8,'little'))
            if extract:
                base,= [b for b,raw in code.items() if b<=k<b+len(raw)]
                h.update(code[base][k-base:k-base+extract])
        return h.hexdigest()
    return dict(pcs=len(valid),work=sum(valid.values()),negative=len(missing),
                negative_work=sum(missing.values()),pc_counts=digest(0),pc_windows=digest(15))
