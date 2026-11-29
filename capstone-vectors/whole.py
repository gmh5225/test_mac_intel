import os,random,subprocess as sp
from fixed_program import FixedProgram

def compare(w,programs,save):
    image=FixedProgram(w,'replay',save)
    rows={};timing={}
    stages=('base','minimal','fixed')
    tags=[t+s for t in stages for s in ('','-copy')]
    for name,(text,ranges,guest) in programs.items():
        original=sum(int(row.split()[1])for row in ranges.read_text().splitlines()if row.strip())
        for mode in (0,1):
            key=name+'/'+str(mode)
            def invoke(tag,action,n):
                row=list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',image.select(tag),action,guest,text,ranges,str(mode),str(n)],text=True).split()))
                assert len(row)==9 and row[4]+row[5]==n*original,(key,action,n,row,original)
                return row
            truth=invoke('base','oracle',1)
            actual={t:invoke(t,'audit',1)[2:] for t in stages}
            assert all(v[:5]==truth[2:7]for v in actual.values()) and len({tuple(v)for v in actual.values()})==1,(key,actual,truth)
            rows[key]=dict(expected_bytes=original,oracle=truth[2:7],audits=actual);save('whole-array-records',rows)
            sample=invoke('base','time',1)
            n=max(1,round(16_000_000/max(sample[:2])));expected=invoke('base','time',n)[2:]
            rand=random.Random('normal-array-all-input/'+key);blocks=[]
            for unused in range(17):
                order=tags.copy();rand.shuffle(order);times={}
                for tag in order+order[::-1]:
                    z=invoke(tag,'time',n);assert z[2:]==expected
                    pair=times.setdefault(tag,[0,0]);pair[0]+=z[0];pair[1]+=z[1]
                blocks.append(times)
            timing[key]=dict(reps=n,fields=expected,cycles=blocks);save('whole-array-times',timing)
    assert len(rows)==len(timing)==24

