"""Compare AT&T operand-program storage with the original emitted helper sequence."""
from collections import Counter
import hashlib,re
def generate(text, mnemonic, printer, layout):
    arrays=list(mnemonic['TABLE'].finditer(text))
    assert [x[2]for x in arrays]==['OpInfo0','OpInfo1','OpInfo2']
    columns=[[int(row[2])for row in mnemonic['ROW'].finditer(a[3]+'\n')]for a in arrays]
    names=[[row[4]for row in mnemonic['ROW'].finditer(a[3]+'\n')]for a in arrays]
    assert all(v==names[0] for v in names)
    full=[a|(b<<32)|(c<<48)for a,b,c in zip(*columns)]
    sized=mnemonic['SIZED_APPEND'].search(text)
    assert int(sized[2])==50 and int(sized[3])==31 and 'Bits & 16383' in sized[0]
    offset=14;length_bits=5;shift=50
    name_mask=(1<<offset)-1
    fragment_mask=(1<<shift)-(1<<offset)
    parts=[w&fragment_mask for w in full]
    pool=list(dict.fromkeys(parts));ids={v:i for i,v in enumerate(pool)}
    rowbits=offset+length_bits
    records=[(w&name_mask)|((w>>shift)<<offset)|(ids[p]<<rowbits)for w,p in zip(full,parts)]
    assert max(records)<1<<32
    assert all(((x&name_mask)|((x>>offset&31)<<shift)|pool[x>>rowbits])==w for x,w in zip(records,full))
    start=text.index('  // Fragment 0')
    final=text[start:]
    # Normalize TableGen's one-bit two-arm form before passing it to the
    # canonical strict switch parser. It then validates both arms just like
    # every other fragment, including helper arguments and terminal returns.
    conditional=re.compile(r'  if \(\(Bits >> (\d+)\) & 1\) \{\n(.*?)\n  \} else \{\n(.*?)\n  \}',re.S)
    def normalize(m):
        return ('  switch ((uint32_t)((Bits >> '+m[1]+') & 1)) {\n'
                '  default:\n  case 0:\n'+m[3]+'\n    break;\n  case 1:\n'+m[2]+'\n    break;\n  }')
    normalized,count=conditional.subn(normalize,final)
    assert count==2
    fragments=printer['fragments'](normalized)
    assert len(fragments)==9 and [z[0]for z in fragments]==[14,21,28,34,38,42,45,48,49]
    def sequence(w):
        body=[]
        for field,mask,cases in fragments:
            body+=cases[(w>>field)&mask]
            if body[-1]=='return;':return tuple(body)
        raise ValueError('Missing terminal return')
    sequences=[sequence(v)for v in pool]
    assert len(set(sequences))==len(pool) and all(sequences[x>>rowbits]==sequence(w)for x,w in zip(records,full))
    def table(kind,name,values,width):
        rows=['    '+', '.join(f'UINT{width}_C(0x{v:x})'for v in values[i:i+6])+','for i in range(0,len(values),6)]
        return '  static const '+kind+' '+name+'[] = {\n'+'\n'.join(rows)+'\n  };\n'
    a=text.rfind('\n',0,arrays[0].start())+1
    b=text.index('  unsigned int opcode =',arrays[-1].end())
    open_fn=text[:a]
    assert all(not text[r.end():s.start()].strip() for r,s in zip(arrays,arrays[1:]))
    assert not text[arrays[-1].end():b].strip()
    if layout=='words':
        output=open_fn+table('uint64_t','AsmPlans',full,64)
        output+='  const unsigned int opcode = MCInst_getOpcode(MI);\n  const uint64_t Bits = AsmPlans[opcode];\n'+sized[0]+'\n'+final
        packed=b''.join(w.to_bytes(8,'little')for w in full)
    else:
        assert layout in ('dictionary','direct')
        output=open_fn+table('uint32_t','PrintRecords',records,32)
        if layout=='dictionary':output+=table('uint64_t','Fragments',pool,64)
        output+='  const uint32_t record = PrintRecords[MCInst_getOpcode(MI)];\n  SStream_concat0_n(O, AsmStrs+(record & 16383)-1, (size_t)((record >> 14) & 31));\n'
        if layout=='dictionary':
            output+='  const uint64_t Bits = Fragments[record >> 19];\n'+final
        else:
            cases=[]
            for i,sequence_ in enumerate(sequences):
                cases.append('  case '+str(i)+':\n'+''.join('    '+call+'\n'for call in sequence_))
            output+='  switch (record >> 19) {\n'+''.join(cases)+'  }\n}\n'
        packed=b''.join(v.to_bytes(4,'little')for v in records)
    return output,packed,dict(layout=layout,opcodes=len(full),paths=len(pool),fragment_count=len(fragments),rows_sha256=hashlib.sha256(packed).hexdigest(),storage_bytes=len(packed)+(8*len(pool)if layout=='dictionary'else 0),max_calls=max(len(s)-1 for s in sequences),verified_actions=sum(len(sequences[x>>rowbits])-1 for x in records),ordered_sha256=hashlib.sha256('\n'.join('|'.join(sequence(w))for w in full).encode()).hexdigest())

