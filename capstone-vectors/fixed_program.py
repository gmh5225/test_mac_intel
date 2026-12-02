"""Run all variants from a single executable path, inode and file length."""
import errno
import time
import hashlib
import os
import shutil

class FixedProgram:
    def __init__(self, work, stem, save):
        stages = ('base', 'leaf')
        digest = lambda data: hashlib.sha256(data).hexdigest()
        raw = {}
        for stage in stages:
            original=(work/(stem+'-'+stage)).read_bytes()
            assert (work/(stem+'-'+stage+'-copy')).read_bytes()==original
            raw[stage]=original
            from writer_layout import capture
            save('layout-'+stem+'-'+stage,capture(work/(stem+'-'+stage)))
        size=max(map(len,raw.values()))
        if __import__("platform").machine()=="x86_64":size=max(size, {'score': 19517128, 'att': 19517128, 'api': 13012824, 'foreign': 13012720}[stem])
        padded={k:v+bytes(size-len(v)) for k,v in raw.items()}
        self.data={k:memoryview(v)for k,v in padded.items()}
        spans=[]
        for off in range(0,size,4096):
            end=min(size,off+4096)
            if len({v[off:end]for v in padded.values()})==1:continue
            if spans and spans[-1][1]==off:spans[-1][1]=end
            else:spans.append([off,end])
        self.parts=spans or [[0,min(4096,size)]]
        self.path=work/(stem+'-selected')
        self.path.write_bytes(padded['base']);self.path.chmod(0o755)
        self.inode=self.path.stat().st_ino;self.size=size;self.hashes={k:digest(v)for k,v in padded.items()}
        self.checked={};self.save=save;self.stem=stem
    def select(self,tag):
        stage=tag.removesuffix('-copy');data=self.data[stage]
        # The previous Linux exec may briefly hold this inode after waitpid.
        # Only retry the untimed open; keep the path, inode and measured bytes.
        deadline = time.monotonic() + 2
        while True:
            try:
                active = self.path.open('r+b', buffering=0)
                break
            except OSError as error:
                if error.errno != errno.ETXTBSY or time.monotonic() >= deadline:
                    raise
                time.sleep(0.001)
        with active as f:
            st=os.fstat(f.fileno());assert st.st_ino==self.inode and st.st_size==self.size
            for a,b in self.parts:
                assert os.pwrite(f.fileno(),data[a:b],a)==b-a
        if tag not in self.checked:
            sha=hashlib.sha256(self.path.read_bytes()).hexdigest();assert sha==self.hashes[stage]
            self.checked[tag]=sha
            self.save('fixed-path-'+self.stem,dict(verified=self.checked,inode=self.inode,size=self.size,spans=len(self.parts),bytes_written=sum(b-a for a,b in self.parts)))
        return self.path

