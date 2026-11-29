"""Emit checked Intel operand programs from the original canonical fragment traces."""
import hashlib,re
from functools import lru_cache
from factor import partition

@lru_cache(maxsize=2)
def analyze(text,base_dir):
    import runpy
    from pathlib import Path
    root=Path(base_dir)
    m=runpy.run_path(str(root/'x86_mnemonic_sizes.py'));p=runpy.run_path(str(root/'x86_printer_dispatch.py'))
    source=p['original_writer'](text);arrays=list(m['TABLE'].finditer(source))
    names=[[z[4] for z in m['ROW'].finditer(a[3]+'\n')]for a in arrays]
    words=[[int(z[2])for z in m['ROW'].finditer(a[3]+'\n')]for a in arrays]
    assert len(arrays)==2 and [int(a[1]) for a in arrays]==[32,32] and names[0]==names[1]
    records=[a+(b<<32)for a,b in zip(*words)]
    sizes=m['SIZED_APPEND'].search(source);assert tuple(map(int,sizes.groups()))==(16383,59,31)
    fs=p['fragments'](source[source.index('  // Fragment 0'):]);paths=[]
    for w in records:
        seq=[]
        for shift,mask,arms in fs:
            seq.extend(arms[(w>>shift)&mask])
            if seq[-1]=='return;':break
        assert seq[-1]=='return;' and 'return;' not in seq[:-1]
        paths.append(tuple(seq[:-1]))
    maximum=max(p['path_extent'](path+('return;',),(w>>59)&31)for path,w in zip(paths,records))
    budget=[(1<<b,1<<(16-b))for b in range(6,12)]
    pre,suf,division=partition(paths,budget)
    assert (len(pre)-1).bit_length()+(len(suf)-1).bit_length()<=16
    for path in paths:
        i,j=division[path]
        assert pre[i]+suf[j]==path
    return records,paths,pre,suf,division,maximum

def table(name,values,bits):
    entries=['    '+', '.join(hex(v) for v in values[i:i+8])+',' for i in range(0,len(values),8)]
    return '  static const uint%d_t %s[] = {\n'%(bits,name)+'\n'.join(entries)+'\n  };\n'

def arms(selector,programs,end):
    lines=['  switch ('+selector+') {']
    for i,calls in enumerate(programs):
        lines+=['  case '+str(i)+':',*['    '+c for c in calls],'    '+end]
    return '\n'.join(lines+['  }\n'])

def generate(original,body,tools,layout):
    records,paths,pre,suf,div,maximum=analyze(original,str(tools))
    assert re.search(r'X86_PRINTER_MAX_LENGTH = '+str(maximum)+r'\b',body)
    limit=body.index('#elif defined(CAPSTONE_X86_PRECHECKED_PRINT)')
    a=body.index('static void X86Recipe1(',limit);b=body.index('\n#else\n',body.index('  X86RecipeHandlers[recipe](MI, O);',a))
    header='static void printInstruction(MCInst *MI, SStream *O)\n{\n'
    prog=list(dict.fromkeys(paths));ind={p:i for i,p in enumerate(prog)};shift=(len(pre)-1).bit_length()
    mn=[(v&16383)|(((v>>59)&31)<<14)for v in records]
    if layout=='direct':
        rows=[v|(ind[path]<<19)for v,path in zip(mn,paths)];bits=32
    else:
        assert layout in ('wide','split')
        rows=[v|(div[path][0]<<19)|((div[path][1]<<(19+shift)) if layout=='wide' else 0)for v,path in zip(mn,paths)]
        bits=64 if layout=='wide' else 32
    code=header+table('PrintRecords',rows,bits)
    extra=b''
    if layout=='split':
        suffix=[div[p][1]for p in paths];assert max(suffix)<256
        code+=table('Suffix',suffix,8);extra=bytes(suffix)
    for n,(v,path,m) in enumerate(zip(rows,paths,mn)):
        assert (v&((1<<19)-1))==m
        if layout=='direct':assert prog[v>>19]==path
        else:
            pis=(v>>19)&((1<<shift)-1);sis=(v>>(19+shift))if layout=='wide'else extra[n]
            assert pre[pis]+suf[sis]==path
    code+='  const unsigned opcode = MCInst_getOpcode(MI);\n  const uint%d_t record = PrintRecords[opcode];\n'%bits
    code+='  SStream_concat0_n(O, AsmStrs + (record & 16383) - 1, (size_t)((record >> 14) & 31));\n'
    if layout=='direct':code+=arms('record >> 19',prog,'return;')
    else:
        code+=arms('(record >> 19) & '+str((1<<shift)-1),pre,'break;')
        code+=arms('record >> '+str(19+shift)if layout=='wide'else'Suffix[opcode]',suf,'return;')
    out=body[:a]+code+'}\n'+body[b:];packed=b''.join(x.to_bytes(bits//8,'little')for x in rows)
    return out,packed,extra,dict(layout=layout,rows=len(rows),paths=len(prog),prefixes=len(pre),suffixes=len(suf),extent=maximum,table_bytes=len(packed)+len(extra),table_sha256=hashlib.sha256(packed+extra).hexdigest(),actions=sum(map(len,prog))if layout=='direct'else sum(map(len,pre))+sum(map(len,suf)),ordered_sha256=hashlib.sha256('\n'.join('|'.join(p) for p in paths).encode()).hexdigest())

