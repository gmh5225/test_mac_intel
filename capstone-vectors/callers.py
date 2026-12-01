"""Attribute libc leaf samples to verified direct calls in the same non-PIE ELF executable."""
from pathlib import Path
from collections import Counter
import re,struct,subprocess as sp
from libc_cost import operation
targets={
    'memset':'memset','__memset_chk':'memset','bzero':'memset','__bzero':'memset',
    'memcpy':'memcpy/memmove','memmove':'memcpy/memmove','__memcpy_chk':'memcpy/memmove','__memmove_chk':'memcpy/memmove',
    'strlen':'strlen/strnlen','strnlen':'strlen/strnlen'}
class DirectCalls:
    def __init__(self,program,locations=None):
        self.calls={}
        if locations:
            entries=locations.instructions.items()
        else:
            entries=[];name='';start=0
            for line in sp.check_output(['objdump','-d','--no-show-raw-insn',program],text=True).splitlines():
                sym=re.match(r'^([0-9a-fA-F]+) <(.+)>:$',line)
                if sym:name=sym[2];start=int(sym[1],16);continue
                ins=re.match(r'^\s*([0-9a-fA-F]+):\s+(.+)$',line)
                if ins:
                    pc=int(ins[1],16);entries.append((pc,(name,pc-start,ins[2])))
        for pc,(name,offset,asm) in entries:
            m=re.match(r'^(callq?|bl)\s+(?:0x)?[0-9a-f]+\s+<([^>]+)@plt>',asm.strip())
            if m and m[2] in targets:
                ret=pc+(4 if m[1]=='bl'else 5)
                self.calls[ret]=(targets[m[2]],name+'+0x'+format(offset,'x'))
    def count(self,trace,maps,links,stacks):
        ranges=[]
        for ln in maps.read_text().splitlines():
            row=ln.split(None,5)
            if len(row)==6 and 'x' in row[1]and Path(row[5].strip()).name=='libc.so.6':
                ranges.append(tuple(int(x,16)for x in row[0].split('-')))
        assert ranges
        data=trace.read_bytes();buf=links.read_bytes();magic,count,_=struct.unpack_from('<3Q',data);assert count==len(stacks) and len(buf)==8*count
        pos=24;result=Counter();seen=Counter()
        for (ret,),stack in zip(struct.iter_unpack('<Q',buf),stacks):
            hdr,_,pc=struct.unpack_from('<3Q',data,pos);pos+=8*((hdr&0xffffffff)+2)
            if not any(a<=pc<b for a,b in ranges):continue
            family=operation(stack[0])
            if family not in targets.values():continue
            seen[family]+=1
            match=self.calls.get(ret)
            site=match[1] if match and match[0]==family else '(unresolved)'
            result[family+'\t'+site]+=1
        assert pos==len(data)and sum(result.values())==sum(seen.values())
        return dict(result)

