import hashlib,io,json,subprocess as sp,struct,tarfile
from pathlib import Path
sha=lambda data:hashlib.sha256(data).hexdigest()
COMMIT='e3234a15a707cc0b79b78acee40773895350d5d7'
URL='https://codeload.github.com/cilium/ebpf/tar.gz/'+COMMIT
NAMES=('cgroup_skb','kprobe','kprobe_percpu','ringbuffer','tcprtt','tcx','tracepoint_in_c','xdp')
def samples(work,manifest=None):
    file=work/'cilium-ebpf.tgz';sp.run(['curl','-fsSL','--retry','3','--max-time','100',URL,'-o',file],check=True)
    package=file.read_bytes();file.unlink()
    meta=dict(revision=COMMIT,url=URL,sha256=sha(package),programs={})
    if manifest:assert meta['sha256']==manifest['sha256']
    with tarfile.open(fileobj=io.BytesIO(package)) as tar:
        for name in NAMES:
            member='ebpf-'+COMMIT+'/examples/'+name+'/bpf_bpfeb.o';raw=tar.extractfile(member).read()
            assert raw[:6]==b'\x7fELF\x02\x02' and struct.unpack_from('>H',raw,18)[0]==247
            off=struct.unpack_from('>Q',raw,40)[0];size,count,index=struct.unpack_from('>HHH',raw,58);assert size==64
            secs=[struct.unpack_from('>IIQQQQIIQQ',raw,off+k*size)for k in range(count)]
            hdr=secs[index];labels=raw[hdr[4]:hdr[4]+hdr[5]]
            text=bytearray();ranges=[];rows=[]
            for key,typ,flags,addr,pos,n,*rest in secs:
                if typ!=1 or not(flags&4) or not n:continue
                v=raw[pos:pos+n];label=labels[key:labels.index(b'\0',key)].decode();assert len(v)==n and n%8==0
                ranges.append(f'{len(text)} {n} {addr}');rows.append(dict(section=label,bytes=n,sha256=sha(v)));text+=v
            assert rows
            (work/(name+'.be')).write_bytes(text);(work/(name+'.spans')).write_text('\n'.join(ranges)+'\n')
            meta['programs'][name]=dict(member=member,sha256=sha(raw),sections=rows)
    if manifest:assert manifest==meta
    return meta

