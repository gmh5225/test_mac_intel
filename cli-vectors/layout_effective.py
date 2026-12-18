import subprocess as sp

def get(*argv):
    return sp.check_output(argv,text=True)

def relocation_map(executable, sections):
    relevant = set(sections).intersection(('.text', '.rodata', '.cs_arm_detail_init', '.cs_aarch64_detail_init', '.data.rel.ro'))
    mappings = {name: {} for name in relevant}
    active = None
    for line in get('readelf', '-Wr', executable).splitlines():
        if line.startswith('Relocation section '):
            prefix = line.split("'")[1]
            active = prefix.removeprefix('.rela') if prefix.startswith('.rela') else None
            continue
        if active not in mappings:
            continue
        cells = line.split()
        if len(cells) < 7 or not cells[2].startswith('R_X86_64_'):
            continue
        location = int(cells[0], 16) - sections[active]['address']
        mappings[active][location] = (cells[2], int(cells[3], 16), cells[4],
                                      (1 if cells[5] == '+' else -1) * int(cells[6], 16))
    return mappings


def effective_changes(name, before, after, counts, slots):
    offsets = set()
    expected = {'R_X86_64_64': (8, False), 'R_X86_64_PC32': (4, True),
                'R_X86_64_PLT32': (4, True), 'R_X86_64_GOTPCRELX': (4, True),
                'R_X86_64_GOTPCREL': (4, True),
                'R_X86_64_REX_GOTPCRELX': (4, True), 'R_X86_64_32': (4, False),
                'R_X86_64_32S': (4, False)}
    old_address, a, old_relocs = before
    new_address, b, new_relocs = after
    assert len(a)==len(b)
    changed = {i for i,(x,y) in enumerate(zip(a,b)) if x!=y}
    matching, observed = [], []
    for offset, old in old_relocs.items():
        kind, target, symbol, addend = old
        width, relative = expected.get(kind, (4, False))
        touched = set(range(offset, offset + width)) & changed
        if not touched:
            continue
        new = new_relocs.get(offset)
        av = int.from_bytes(a[offset:offset+width], 'little', signed=relative)
        bv = int.from_bytes(b[offset:offset+width], 'little', signed=relative)
        p_change = (new_address-old_address) if relative else 0
        same_symbol = new and (new[0],new[2]) == (kind,symbol)
        same_addend = new and new[3]==addend
        same_relocation_effect = same_symbol and bv-av == new[1]+new[3]-target-addend-p_change
        data_section = counts.get(symbol)
        same_section_target = (same_relocation_effect and data_section and
                               0<=addend+(4 if relative else 0)<data_section[0] and
                               0<=new[3]+(4 if relative else 0)<data_section[1])
        resolved = kind in expected and same_relocation_effect and (same_addend or same_section_target)
        if not resolved and 'GOTPCREL' in kind and same_symbol and same_addend:
            addresses=(old_address+offset+av-addend,new_address+offset+bv-addend)
            got=[got_ref(slots[tag], a, node) for tag,a,node in
                 zip(('isolated','record'),addresses,(old,new))]
            resolved = got[0] is not None and got[0] == got[1]
        else:
            got = []
        detail = dict(got=got, offset=hex(offset), bytes=len(touched), before=old, after=new,
                      value=[av,bv], same_effect=bool(resolved))
        observed.append(detail)
        if resolved:
            offsets |= touched
            matching.append(detail)
    return dict(section=name,complete=changed==offsets,changed=len(changed),compared=len(a),
                covered=len(offsets),observed=len(observed),
                unresolved=[x for x in observed if not x['same_effect']][:60],
                unexpected=[hex(i) for i in sorted(changed-offsets)[:70]],
                examples=matching[:18])


def got_entries(exe):
    segments = []
    payload = exe.read_bytes()
    for line in get('objdump','-h',exe).splitlines():
        words=line.split()
        if len(words)<7 or words[1] not in ('.got','.got.plt'):
            continue
        size, address, offset = (int(words[i],16) for i in (2,3,5))
        segments.append((address, payload[offset:offset+size]))
    relocations = {}
    current = False
    for line in get('readelf','-Wr',exe).splitlines():
        if line.startswith('Relocation section '):
            current = line.split("'")[1] in ('.rela.dyn','.rela.plt')
            continue
        if not current:
            continue
        words=line.split()
        if len(words)<4 or not words[2].startswith('R_X86_64_'):
            continue
        slot=int(words[0],16)
        if words[2] in ('R_X86_64_GLOB_DAT','R_X86_64_JUMP_SLOT') and len(words)>4:
            relocations[slot]=('symbol',words[4])
        elif words[2]=='R_X86_64_RELATIVE':
            relocations[slot]=('address',int(words[3],16))
    return segments,relocations


def got_ref(table, address, operand):
    segments,relocations=table
    _,expected,name,_=operand
    material=relocations.get(address)
    if material:
        if material == ('symbol',name) or material == ('address',expected) and expected:
            return name
        return None
    for start,data in segments:
        if start <= address <= start+len(data)-8:
            stored=int.from_bytes(data[address-start:address-start+8],'little')
            if expected and stored==expected:
                return name
    return None


def effective_proof(old, new):
    def parse(exe):
        raw=exe.read_bytes()
        out={}
        for line in get('objdump','-h',exe).splitlines():
            f=line.split()
            if len(f)>=7 and f[0].isdigit():
                size,address,offset=(int(f[i],16) for i in (2,3,5))
                out[f[1]]=dict(address=address,size=size,offset=offset)
        reloc=relocation_map(exe,out)
        regions={name:(out[name]['address'],raw[out[name]['offset']:out[name]['offset']+out[name]['size']],r)
                 for name,r in reloc.items()}
        return out,regions,got_entries(exe)
    a,ar,x=parse(old)
    b,br,y=parse(new)
    counts={k:(n['size'],b[k]['size']) for k,n in a.items() if k in b}
    slots={'isolated':x,'record':y}
    measured={}
    for k,r in ar.items():
        if k not in br or len(r[1])!=len(br[k][1]):
            measured[k]=dict(complete=False,reason='section size changed')
        else:
            measured[k]=effective_changes(k,r,br[k],counts,slots)
    addresses={k:[a.get(k,{}),b.get(k,{})] for k in ('.text','.rodata','.eh_frame_hdr','.eh_frame','.data.rel.ro','.got','.got.plt')}
    return dict(complete=all(q['complete'] for q in measured.values()),regions=measured,sections=addresses)
