"""Measure uninstrumented decoding of consecutive real instruction windows, grouped by fallback frequency."""
from pathlib import Path
from collections import Counter,defaultdict
import hashlib,json,math,os,platform,random,statistics,subprocess as sp

def profile(cases,runner,label,work,save,maps,bias):
    from costs import profile_work
    affinity=['setarch',platform.machine(),'-R']
    def call(*argv):return sp.check_output(argv,text=True)
    def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()
    def emit(path,entries):path.write_text(''.join('%d %d %d\n'%tuple(row)for row in entries))
    def read_index(path):return [tuple(map(int,line.split()))for line in path.read_text().splitlines()]
    def resolve(spans,labels):
        groups=defaultdict(list);joined=[];statistics_by=defaultdict(Counter);total=Counter()
        with labels.open()as source:
            for start,size,ip in spans:
                offset=0
                while offset<size:
                    address=ip+offset;length=0;counts=Counter()
                    for _ in range(64):
                        pc,l,uid,route=next(source).split();n=int(l)
                        assert int(pc)==address+length and route in ('B','D','G','R','I') and ((n>0)==(route!='I'))
                        counts[route]+=1;length+=n or 1
                        assert offset+length<=size
                        if offset+length==size:break
                    full=counts['G']+counts['R'];number=counts.total()
                    if number<64:name='tail'
                    elif counts['I']:name='invalid'
                    elif full==0:name='direct'
                    elif full<=4:name='one-to-four'
                    else:name='five-plus'
                    record=start+offset,length,address;joined.append(record);groups[name].append(record);offset+=length
                    counts.update({'bytes':length,'rows':number,'spans':1});statistics_by[name]+=counts;total+=counts
            assert not source.read(1)
        return groups,joined,statistics_by,total
    results={};exec_hash=digest(runner);order_seed=os.environ['GITHUB_RUN_ID']+'/'+platform.machine()
    names=('jpeg-avx2-i386','putty-32-0.85','openssl-ifma','libmvec-amd64')
    for name in names:
        for mode in (1,2):
            case=name+'/'+str(mode);_,data,index,bits=cases[case];labels=work/'labels';original=read_index(index)
            call(label,bits,str(mode),data,index,labels)
            groups,joined,stats,total=resolve(original,labels)
            split=work/'all.tsv';emit(split,joined);again=work/'labels-split';call(label,bits,str(mode),data,split,again)
            assert total['bytes']==sum(n for _,n,_ in original)
            changed=Counter();examples=[]
            from itertools import zip_longest
            with labels.open()as left,again.open()as right,data.open('rb')as binary:
                for x,y in zip_longest(left,right):
                    assert x and y,(case,'record count')
                    l=x.split();z=y.split();assert l[:3]==z[:3],(case,'address, length or ID changed',l,z)
                    if l[3]!=z[3]:
                        changed[l[3]+'/'+z[3]]+=1
                        if len(examples)<12:examples.append(dict(address=int(l[0]),length=int(l[1]),id=int(l[2]),original=l[3],window=z[3]))
            # The release can legally decline a specialized record when the available suffix is shorter.
            # Build each timing index using the actual fast/fallback decision observed at that window end.
            original_counts=dict(total);groups,verify_joined,stats,total=resolve(joined,again)
            assert verify_joined==joined and total['rows']==original_counts['rows'] and total['bytes']==original_counts['bytes']
            audit=call(runner,'audit','0','1',data,split,bits).splitlines()
            assert len(audit)==len(joined)
            assert all(int(v[3])==int(v[4]) and int(v[1])==int(v[5]) for line in audit if(v:=line.split()))
            record={}
            for group in ('direct','five-plus'):
                entries=groups.get(group,[])
                if not entries:continue
                # Use quantile midpoints, preserving original order, within a bucket.
                n=min(8,len(entries));chosen=[entries[((2*i+1)*len(entries))//(2*n)]for i in range(n)]
                path=work/'selected.tsv';emit(path,chosen);trace=work/'selected.labels';call(label,bits,str(mode),data,path,trace)
                counters=Counter(z.split()[3]for z in trace.read_text().splitlines());full=counters['G']+counters['R'];rows=sum(counters.values());assert rows==64*n and not counters['I']
                assert (group=='direct'and full==0)or(group=='five-plus' and full>=5*n)
                engines={}
                for engine in ('private','capstone','fast'):
                    engines[engine]=profile_work(runner,path,data,bits,mode,engine,work,maps,bias,rows,n)
                reference=engines['private']['observed'][:3];assert all(z['observed'][:3]==reference for z in engines.values())
                record[group]=dict(engines=engines,spans=chosen,sample_sha256=digest(path),routes=dict(counters),available=len(entries))
                results[case]=record;save('real-work',results)
    assert digest(runner)==exec_hash
    return len(results)
