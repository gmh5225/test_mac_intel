"""Record whether the control differs at the selected fallback branch only, after final linking."""
from pathlib import Path
from hashlib import sha256
from elftools.elf.elffile import ELFFile
def image(path):
    with Path(path).open('rb')as fd:
        ef=ELFFile(fd);data={};syms={}
        for s in ef.iter_sections():
            if s['sh_flags']&2:
                data[s.name]=(s['sh_addr'],s['sh_size'],s['sh_flags'],s['sh_addralign'],s.data())
        for sym in ef.get_section_by_name('.symtab').iter_symbols():
            if sym['st_info']['type']=='STT_FUNC' and isinstance(sym['st_shndx'],int) and sym['st_size']:
                sec=ef.get_section(sym['st_shndx']);key=sec.name+'/'+sym.name
                syms.setdefault(key,[]).append((sym['st_value'],sym['st_size']))
        for v in syms.values():v.sort()
        return data,syms
def compare(left,right):
    a,af=image(left);b,bf=image(right);names=set(a)|set(b)
    moved={s:[a[s][:4]if s in a else None,b[s][:4]if s in b else None]for s in names if s not in a or s not in b or a[s][:4]!=b[s][:4]}
    changes={}
    for s in names & a.keys() & b.keys():
        aa,bb=a[s],b[s]
        if aa[-1]==bb[-1]:continue
        diffs=[i for i,(x,y)in enumerate(zip(aa[-1],bb[-1])) if x!=y]
        changes[s]=dict(bytes=len(diffs)+abs(aa[1]-bb[1]),first=diffs[:24],left=sha256(aa[-1]).hexdigest(),right=sha256(bb[-1]).hexdigest())
    branch=[(k,vals)for k,vals in af.items()if k.endswith('/decodeScanResultFallback')];assert len(branch)==1
    sec=branch[0][0].split('/',1)[0];(addr,size),=branch[0][1]
    layout_deltas={k:[af.get(k),bf.get(k)]for k in set(af)|set(bf)if af.get(k)!=bf.get(k)}
    exact=not moved and not layout_deltas and sec in changes and set(changes)<={sec,'.note.gnu.build-id'}
    if exact:
        origin=addr-a[sec][0];x,y=a[sec][-1],b[sec][-1]
        exact=x[:origin]==y[:origin] and x[origin+size:]==y[origin+size:]
    return dict(layout_identical=not moved and not layout_deltas,only_fallback_branch_and_build_id=exact,sections_moved=moved,functions_moved=len(layout_deltas),examples=dict(list(sorted(layout_deltas.items()))[:15]),changed_sections=changes)
def measure(r,w,save,stages):
    proof={}
    for client in ('score','api','foreign','att'):
        proof[client]={a+'/'+b:compare(w/(client+'-'+a),w/(client+'-'+b))for a,b in (('shadow','active'),('base','shadow'))}
    save('scan-layout-counterfactual',proof)

