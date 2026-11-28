import hashlib,os,shutil
class Image:
 def __init__(self,work,family):
    self.path=work/(family+'-selected')
    raw={tag:(work/(family+'-'+tag)).read_bytes() for tag in ('base','fixed','matched')}
    self.size=max(map(len,raw.values()))
    self.raw={tag:data+bytes(self.size-len(data)) for tag,data in raw.items()}
    self.hashes={tag:hashlib.sha256(data).hexdigest() for tag,data in self.raw.items()}
    assert len(set(self.hashes.values()))==3
    block=os.sysconf('SC_PAGESIZE');self.blocks=[(i,min(i+block,self.size))for i in range(0,self.size,block) if len({data[i:i+block]for data in self.raw.values()})>1]
    self.path.write_bytes(self.raw['base']);self.path.chmod(0o700);self.inode=self.path.stat().st_ino
    self.checked=set();self.count=0
 def select(self,tag):
    data=self.raw[tag]
    with self.path.open('r+b',buffering=0) as f:
        for i,end in self.blocks:
            f.seek(i);assert f.write(memoryview(data)[i:end])==end-i
    s=self.path.stat();assert s.st_ino==self.inode and s.st_size==self.size
    if tag not in self.checked:
        assert hashlib.sha256(self.path.read_bytes()).hexdigest()==self.hashes[tag]
        self.checked.add(tag)
    self.count+=1
    return self.path
 def receipt(self):
    assert self.checked==self.raw.keys()
    return dict(trials=self.count,identities=self.hashes,inode=self.inode,size=self.size,changed_pages=len(self.blocks))
