from bisect import bisect_right
from pathlib import Path
import hashlib,os,subprocess as sp

def measure_all(r,w,cases,save):
    opt=['cs_malloc','clock','strlen','memcpy','memmove','memset']
    sp.run(['clang','-O2','-std=c11','-fno-builtin','-I',r.parent/'source/include','-c',r/'copies.c','-o',w/'copies.o'],check=True)
    lib,=(w/'build').rglob('libcapstone.a')
    exe=w/'diagnostic'
    sp.run(['clang++',w/'driver.o',w/'copies.o',lib,w/'adapter/target/release/libiced_compare.a','-lpthread','-lm','-ldl','-no-pie',*['-Wl,--wrap='+s for s in opt],'-o',exe],check=True)
    symbols={}
    for line in sp.check_output(['nm','-Sn','--defined-only',exe],text=True).splitlines():
        x=line.split(maxsplit=3)
        if len(x)!=4 or x[2]not in ('t','T','w','W','i','I'):continue
        pos,n=int(x[0],16),int(x[1],16)
        if n and n>symbols.get(pos,('',0))[1]:symbols[pos]=(x[3],n)
    starts=sorted(symbols)
    def caller(ip):
        i=bisect_right(starts,ip-1)-1
        if i<0:return '[unresolved]'
        name,n=symbols[starts[i]]
        return name if ip-1-starts[i]<n else '[unresolved]'
    fields=['other','record','bytes','mnemonic','op_str','detail'];calls=['strlen','memcpy','memmove','memset']
    prefix=['setarch',os.uname().machine,'-R'];dest=w/'transfer.tsv'
    rows={};points=set()
    for name,case in cases.items():
        mode,blob,ranges,bits=case
        if mode not in (1,2):continue
        checked={}
        for tag in ('private','capstone','fast'):
            args=[tag,str(mode),'1',blob,ranges,str(bits)]
            expected=list(map(int,sp.check_output(prefix+[w/'runner',*args],text=True).split()))[2:]
            first=None
            for rep in range(2):
                cmd=sp.check_output(prefix+[exe,*args],env=dict(os.environ,CAPSTONE_TRANSFER_LOG=str(dest)),text=True)
                assert list(map(int,cmd.split()))[2:]==expected
                data=dest.read_bytes();dest.unlink()
                if first is not None:assert first==data
                else:first=data
            counts=[]
            for line in first.decode().splitlines():
                ip,fn,field,n,volume,low,high,*bins=line.split()
                fn=calls[int(fn)];field=fields[int(field)];ip=int(ip,16);b=list(map(int,bins));n,intbytes=int(n),int(volume)
                assert len(b)==23 and sum(b)==n and int(low)*n<=intbytes<=int(high)*n
                counts.append(dict(pc=hex(ip),caller=caller(ip),routine=fn,field=field,calls=n,bytes=intbytes,min=int(low),max=int(high),sizes=b))
                points.add(ip)
            checked[tag]=dict(checks=expected,sha256=hashlib.sha256(first).hexdigest(),sites=counts)
            if tag in ('private','capstone'):
                assert all(sum(a['calls']for a in counts if a['field']==f and a['routine']=='strlen')>=expected[0]for f in ('mnemonic','op_str'))
            else:assert not any(a['field']!='other' for a in counts)
        assert all(item['checks'][:3]==checked['private']['checks'][:3] for item in checked.values())
        rows[name]=checked;save('transfers',rows)
    assert len(rows)==12 and points
    save('control-images',dict(natural=hashlib.sha256((w/'runner').read_bytes()).hexdigest(),wrapped=hashlib.sha256(exe.read_bytes()).hexdigest(),link_wrappers=opt))

