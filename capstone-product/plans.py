"""Build static seven- and eight-byte AT&T print records from the canonical columns."""
import hashlib
import re
import runpy

def build(source,layout):
    path=source/'arch/X86/X86GenAsmWriter.inc';text=path.read_text()
    gen=runpy.run_path(str(source/'suite/synctools/x86_mnemonic_sizes.py'))
    arrays=list(gen['TABLE'].finditer(text))
    assert [m.group(2) for m in arrays]==['OpInfo0','OpInfo1','OpInfo2']
    columns=[];names=[]
    for m,width in zip(arrays,(32,16,8)):
        assert int(m.group(1))==width
        col=[];row_names=[]
        for row in gen['ROW'].finditer(m.group(3)+'\n'):
            val=int(row.group(2));assert val < 1<<width
            col.append(val);row_names.append(row.group(4))
        count=len(re.findall(r'^\s*\d+U,',m.group(3),re.M))
        assert count==len(col)>15000
        if names:assert row_names==names
        else:names=row_names
        columns.append(col)
    words=[a|(b<<32)|(c<<48)for a,b,c in zip(*columns)]
    canonical=b''.join(word.to_bytes(8,'little')for word in words)
    width=int(layout)
    if width==8:
        storage=canonical
        lines=['    '+', '.join(f'UINT64_C(0x{word:014x})'for word in words[i:i+6])+','for i in range(0,len(words),6)]
        decl='  static const uint64_t AsmPlans[] = {\n'+'\n'.join(lines)+'\n  };'
        load='  const uint64_t Bits = AsmPlans[opcode];'
    else:
        assert width==7
        storage=b''.join(word.to_bytes(7,'little') for word in words)+b'\0'
        decl='  static const unsigned char AsmPlans[] = {\n'+'\n'.join('    '+', '.join(f'0x{v:02x}'for v in storage[i:i+28])+','for i in range(0,len(storage),28))+'\n  };'
        load='  uint64_t Bits;\n  memcpy(&Bits, AsmPlans + (size_t)opcode*7, sizeof(Bits));\n  Bits &= UINT64_C(0x00ffffffffffffff);'
    for i,word in enumerate(words):
        part=storage[i*width:i*width+8];assert len(part)==8 and int.from_bytes(part,'little')&0x00ffffffffffffff==word
    assert not text[arrays[0].end():arrays[1].start()].strip() and not text[arrays[1].end():arrays[2].start()].strip()
    text=text[:arrays[0].start()]+decl+text[arrays[-1].end():]
    a=text.index('  uint64_t Bits = 0;');b=text.index('  /* Mnemonic lengths:',a)
    assert text[a:b].count('OpInfo')==3
    path.write_text(text[:a]+load+'\n'+text[b:])
    return dict(storage=storage, entries=len(words),packed_width=width,bytes=len(storage),canonical_sha256=hashlib.sha256(canonical).hexdigest(),storage_sha256=hashlib.sha256(storage).hexdigest(),name_order=hashlib.sha256('\n'.join(names).encode()).hexdigest())

