"""Join interrupted program counters with the instructions of the exact linked executable."""
from collections import Counter
from pathlib import Path
import bisect,re,struct,subprocess as sp
class InstructionLocations:
    def __init__(self, program):
        self.program=program.resolve();self.instructions={};self.keys=[]
        lines=sp.check_output(['objdump','-d','--no-show-raw-insn',program],text=True,errors='replace').splitlines()
        name='';start=0
        for line in lines:
            sym=re.match(r'^([0-9a-fA-F]+) <(.+)>:$',line)
            if sym:start=int(sym[1],16);name=sym[2];continue
            ins=re.match(r'^\s*([0-9a-fA-F]+):\s+(.+)$',line)
            if ins:
                pc=int(ins[1],16);self.instructions[pc]=(name,pc-start,ins[2].strip())
        self.keys=sorted(self.instructions)
        assert len(self.keys)>10000
    def sample(self,path,maps):
        exe=str(self.program);ranges=[]
        for line in maps.read_text().splitlines():
            row=line.split(None,5)
            if len(row)==6 and row[5].strip()==exe and 'x' in row[1]:
                ranges.append(tuple(int(v,16)for v in row[0].split('-')))
        assert ranges
        data=path.read_bytes();magic,count,dropped=struct.unpack_from('<3Q',data);assert not dropped
        pos=24;pcs=Counter();external=0
        while pos<len(data):
            hdr,stamp,pc=struct.unpack_from('<3Q',data,pos);n=hdr & 0xffffffff;assert n
            if any(a<=pc<b for a,b in ranges):pcs[pc]+=1
            else:external+=1
            pos+=8*(n+2)
        assert pos==len(data) and sum(pcs.values())+external==count
        sites=[]
        for pc,hits in pcs.most_common(96):
            i=bisect.bisect_right(self.keys,pc)-1
            assert i>=0 and self.keys[i]<=pc<self.keys[i]+16
            key=self.keys[i];name,offset,op=self.instructions[key]
            window=[(a-key,*self.instructions[a][1:]) for a in self.keys[max(0,i-2):i+3] if self.instructions[a][0]==name]
            sites.append(dict(symbol=name,offset=offset,pc=hex(pc),asm=op,hits=hits,window=window))
        return dict(inside=sum(pcs.values()),external=external,sites=sites)
