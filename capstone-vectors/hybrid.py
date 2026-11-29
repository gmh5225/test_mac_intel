"""Keep Capstone's short Intel recipes and project just the unhandled tails."""
import hashlib,re
from functools import lru_cache
from intel import analyze,arms,table
from factor import partition

def vector_memory(path):
    return any(call.startswith(('printi128mem(','printi256mem(','printi512mem(','printf128mem(','printf256mem(','printf512mem('))for call in path)

@lru_cache(maxsize=2)
def source(original,body,tools):
    records,paths,_,_,_,extent=analyze(original,str(tools))
    a=body.index('static const uint32_t X86RecipeRecords[] = {')
    b=body.index('\n};',a)+3
    rows=[int(m[1])for m in re.finditer(r'(?m)^\s+(\d+)U, // \w+$',body[a:b])]
    assert len(rows)==len(records)==len(paths)
    functions={int(m[1]):tuple(line.strip()for line in m[2].splitlines()if line.strip()and line.strip()!='return;') for m in re.finditer(r'static void X86Recipe(\d+)\(MCInst \*MI, SStream \*O\)\n\{\n(.*?)\n\}',body[:a],re.S)}
    assert set(functions)==set(range(1,len(functions)+1))
    for w,row,path in zip(records,rows,paths):
        assert (row&0x7ffff)==(w&16383)|(((w>>59)&31)<<14)
        if row>>19:assert functions[row>>19]==path
    assert 'X86_PRINTER_MAX_LENGTH = '+str(extent) in body
    return rows,paths,a,b,len(functions)

def generate(original,body,tools,layout):
    rows,paths,a,b,quick=source(original,body,tools)
    assert layout in ('residual','memory','factored')
    remainder=list(dict.fromkeys(p for p,w in zip(paths,rows) if not(w>>19) and (layout!='memory'or vector_memory(p))))
    ids={p:i+1 for i,p in enumerate(remainder)}
    new=[];selected=0
    for w,p in zip(rows,paths):
        if w>>19:
            rec=w
        else:
            i=ids.get(p,0);selected+=i!=0
            rec=w|0x80000000|(i<<19)
            assert (remainder[i-1]==p if i else layout=='memory' and not vector_memory(p)) and (rec>>19)&0xfff==i
        new.append(rec)
    assert max(ids.values())<4096
    # Keep every hot handler, the original prefix table and the precheck in
    # their owning function. Only the unhandled selector calls this routine.
    prefix='  SStream_concat0_n(O, AsmStrs + (record & 16383) - 1, (size_t)((record >> 14) & 31));\n'
    helper='static __attribute__((noinline)) void printSupplemental(MCInst *MI, SStream *O, uint32_t record)\n{\n  unsigned key = (record >> 19) & 4095;\n'
    if layout=='memory':
        helper+='  if (!key) {\n    X86_Intel_printInstructionGeneral(MI, O);\n    return;\n  }\n'
    helper+=prefix
    extra=b''
    if layout=='factored':
        pre,suf,pairs=partition(remainder,[(256,256)])
        assert max(len(pre),len(suf))<=256
        values=[i|(j<<8) for p in remainder for i,j in [pairs[p]]]
        assert all(pre[v&255]+suf[v>>8]==p for p,v in zip(remainder,values))
        helper+=table('fragments',values,16)+'  unsigned program = fragments[key - 1];\n'
        helper+=arms('program & 255',pre,'break;')+arms('program >> 8',suf,'return;')
        extra=b''.join(v.to_bytes(2,'little') for v in values)
        actions=sum(map(len,pre))+sum(map(len,suf))
    else:
        helper+=arms('key - 1',remainder,'return;');actions=sum(map(len,remainder))
    helper+='}\n'
    text=body[:a]+table('X86RecipeRecords',new,32)+helper+body[b:]
    old='  if (!recipe) {\n    X86_Intel_printInstructionGeneral(MI, O);'
    assert text.count(old)==1
    text=text.replace(old,'  if (record & UINT32_C(0x80000000)) {\n    printSupplemental(MI, O, record);')
    packed=b''.join(v.to_bytes(4,'little')for v in new)
    return text,packed,extra,dict(layout=layout,rows=len(rows),quick_handlers=quick,quick_rows=sum(bool(v>>19)for v in rows),projected_paths=len(remainder),projected_rows=selected,general_rows=len(rows)-sum(bool(v>>19)for v in rows)-selected,table_bytes=len(packed)+len(extra),table_sha256=hashlib.sha256(packed+extra).hexdigest(),actions=actions,ordered_sha256=hashlib.sha256('\n'.join('|'.join(p)for p in paths).encode()).hexdigest())

