"""Reassemble the tested object with only its post-mapper gap restored for a causal control."""
from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib,io,json,re,shlex,subprocess as sp
def get(*args,**kw):return sp.check_output(args,**kw)
def sections(p):
    data=ELFFile(io.BytesIO(p.read_bytes()))
    return {s.name:(int(s['sh_addr']),s.data()) for s in data.iter_sections()if s['sh_flags']&2 and s['sh_type']!='SHT_NOBITS'}
def functions(path):
    with path.open('rb') as f:
        elf=ELFFile(f);syms=elf.get_section_by_name('.symtab');out={}
        for s in syms.iter_symbols():
            if s['st_info']['type']!='STT_FUNC' or not s['st_size'] or not isinstance(s['st_shndx'],int):continue
            sec=elf.get_section(s['st_shndx']);offset=s['st_value']-sec['sh_addr']
            if sec.name not in contents:contents[sec.name]=sec.data()
            raw=contents[sec.name][offset:offset+s['st_size']]
            out.setdefault(s.name,[]).append([s['st_value'],s['st_size'],hashlib.sha256(raw).hexdigest()])
        return {k:sorted(v)for k,v in out.items()}
def layout(path):
    global contents
    contents={}
    try:return functions(path)
    finally:contents={}
def gap(base,fixed,build,work,lib):
    obj,=build.rglob('X86Mapping.c.o');before=base['X86_get_insn_id'];after=layout(obj)['X86_get_insn_id']
    assert len(before)==len(after)==1 and before[0][0]==after[0][0]
    n=before[0][1]-after[0][1];assert n>0
    cfg,=[c for c in json.loads((build/'compile_commands.json').read_text())if Path(c['file']).name=='X86Mapping.c']
    args=shlex.split(cfg['command']);o=args.index('-o');args[o+1]=str(work/'map.s');args[args.index('-c')]='-S'
    sp.run(args,cwd=cfg['directory'],check=True)
    s=(work/'map.s').read_text();k=re.search(r'^\s*\.size\s+X86_get_insn_id,[^\n]*$',s,re.M);assert k
    end=s.index('\n',k.end()) if k.end()<len(s) else len(s)
    tail=re.match(r'\n(?:[ \t]*\n)*[ \t]*\.cfi_endproc[^\n]*',s[end:])
    if tail:end+=tail.end()
    assembled=work/'reassembled.o'
    sp.run([args[0],'-c',work/'map.s','-o',assembled],check=True)
    original=sections(obj);fresh=sections(assembled);assert original==fresh,[(k,len(b),len(fresh[k][1])) for k,(_,b) in original.items()if fresh.get(k)!=original[k]]
    (work/'map.s').write_text(s[:end]+'\n\t.space '+str(n)+', 0\n'+s[end:])
    restored=work/obj.name
    sp.run([args[0],'-c',work/'map.s','-o',restored],check=True)
    fx=layout(obj);control=layout(restored)
    assert set(base)==set(fx)==set(control) and control['X86_get_insn_id']==fx['X86_get_insn_id']
    moved=[k for k in fx if [x[0] for x in fx[k]]!=[x[0]for x in base[k]]]
    still=[k for k in fx if [x[0] for x in control[k]]!=[x[0]for x in base[k]]]
    assert moved and not still,(moved,still)
    sp.run(['ar','r',lib,restored],check=True)
    return dict(gap_bytes=n,stock=before,compact=after,matched=control['X86_get_insn_id'],moved=len(moved),unmatched=len(still),object_section_reassembly=True)
def compare(images):
    out={}
    base=images['base']
    for n in ('fixed','matched'):
        src=images[n];delta={}
        for role in ('x86','foreign'):
            a=base[role];b=src[role];keys=set(a)|set(b)
            moved=[k for k in keys if [v[0] for v in a.get(k,[])]!=[v[0]for v in b.get(k,[])]]
            change=[k for k in keys if a.get(k)!=b.get(k)]
            delta[role]=dict(total=len(keys),moved=len(moved),changed=len(change),examples=sorted(moved)[:12],code_changes=sorted(change)[:35])
        out[n]=delta
    return out
