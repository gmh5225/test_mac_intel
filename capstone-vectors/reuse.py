"""Cold-pass upper bounds and a first-two-byte indexed replay simulation for register operands."""
from collections import OrderedDict
from pathlib import Path
import struct
ROW=struct.Struct('=8Q')
class History:
    def __init__(self):
        self.seen={}
        self.lrus={n:OrderedDict() for n in (4,16,64,256)}
        self.sets={n:[None]*n for n in (4,16,64,256)}
        self.hits={k:0 for k in ['unbounded',*[f'lru{n}' for n in self.lrus],*[f'direct{n}' for n in self.sets]]}
        self.entered=0;self.eligible=0;self.drift=0;self.false=0
    def reset(self):
        self.seen.clear()
        for v in self.lrus.values():v.clear()
        for v in self.sets.values():v[:]=[None]*len(v)
    def visit(self,form,raw,off,avail,stamp,size):
        self.entered+=1
        lead=raw[off] if avail==1 else raw[off]|(raw[off+1]<<8)
        index=(lead*2654435761)&0xffffffff
        key=raw[off:off+size] if size else b''
        for n,tab in self.sets.items():
            idx=index>>(32-(n.bit_length()-1));prior=tab[idx]
            if prior and avail>=len(prior[0]) and raw.startswith(prior[0],off):
                if form and prior==(key,stamp):self.hits['direct'+str(n)]+=1
                else:self.false+=1
            if form:tab[idx]=(key,stamp)
        if not form:return
        self.eligible+=1
        if key in self.seen:
            if self.seen[key]==stamp:self.hits['unbounded']+=1
            else:self.drift+=1
        self.seen[key]=stamp
        for n,lru in self.lrus.items():
            if key in lru:
                self.hits['lru'+str(n)]+=lru.pop(key)==stamp
            elif len(lru)==n:lru.popitem(last=False)
            lru[key]=stamp
    def summary(self):
        return dict(attempts=self.entered,eligible=self.eligible,hits=self.hits,different_payload=self.drift,conflicting_direct_matches=self.false)
def assess(raw,trace):
    data=Path(raw).read_bytes();packed=Path(trace).read_bytes();assert len(packed)%ROW.size==0
    tables={(domain,scope):History()for domain in ('public','fallback')for scope in ('file','extent')};seen=set();previous=None;repeated=0;general=0
    for off,ip,span,avail,size,reg,slow,fingerprint in ROW.iter_unpack(packed):
        assert 0<avail<=len(data)-off and size<=min(15,avail)
        if span!=previous:
            for (mode,scope),h in tables.items():
                if scope=='extent':h.reset()
            previous=span
        pos=(off,ip)
        if pos in seen:repeated+=1;continue
        seen.add(pos);general+=slow
        for (domain,scope),hist in tables.items():
            if domain=='fallback' and not slow:continue
            hist.visit(reg,data,off,avail,fingerprint,size)
    return dict(unique_positions=len(seen),duplicate_extent_visits=repeated,fallback=general,scopes={a+'/'+b:v.summary()for(a,b),v in tables.items()})

