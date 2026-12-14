from pathlib import Path
import os,subprocess as sp,tarfile,io,hashlib,json
from firmware_inputs import firmware
def extra(r,w,save):
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    cases={}
    os.link(w/'runner',w/'score-base')
    bios,ix,meta=firmware(w,['base'])
    save('seabios',meta)
    assert meta['extents']>=100
    cases['seabios16']=(bios,ix)
    boot=json.loads((r/'boot-inputs.json').read_bytes());pkg=w/'syslinux.deb'
    run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','150','--output',pkg,boot['package'])
    assert sha(pkg)==boot['package_sha256']
    for label,spec in boot['images'].items():
        fname=w/(label+'.bin')
        data,=[m for m in get('ar','t',pkg).splitlines() if m.startswith('data.tar')]
        with tarfile.open(fileobj=io.BytesIO(sp.check_output(['ar','p',pkg,data]))) as tar:
            fname.write_bytes(tar.extractfile(spec['member']).read())
        assert sha(fname)==spec['binary_sha256'] and fname.stat().st_size==spec['bytes']
        ix=w/(label+'.tsv');ix.write_text(''.join('%d %d %d\n'%tuple(span) for span in spec['ranges']))
        cases['syslinux-'+label]=(fname,ix)
    out={};report={}
    for name,(bin,idx) in cases.items():
        data=bin.read_bytes()
        payload=b''.join(data[o:o+n]for o,n,a in (map(int,line.split()) for line in idx.read_text().splitlines()))
        flat=w/(name+'.text');flat.write_bytes(payload)
        rows=[list(map(int,z.split()))for z in get(w/'runner','audit','0','1',bin,idx,'16').splitlines()]
        assert all(x[3]==x[4] and x[1]==x[5] for x in rows) and sum(x[3] for x in rows)>0
        report[name]=dict(records=sum(x[3] for x in rows),spans=len(rows),sha=sha(flat),extent=sha(idx),size=len(payload))
        out[name]=(flat,bin,idx)
    save('width16',report)
    return out
