"""Measure uninstrumented decoding of consecutive real instruction windows, grouped by fallback frequency."""
from pathlib import Path
from collections import Counter,defaultdict
import hashlib,json,math,os,platform,random,statistics,subprocess as sp

def profile(cases,runner,label,work,save):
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
    names=('jpeg-avx2-i386','libssl3t64-i386','putty-32-0.85','putty-64-0.85','openssl-ifma','libmvec-amd64')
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
            paths={'original':index,'all':split}
            for group,entries in groups.items():
                f=work/(group+'.tsv');emit(f,entries);paths[group]=f
            record={'distribution':stats,'total':total,'index_sha256':digest(index),'labels_sha256':digest(labels),'actual_window_labels_sha256':digest(again),'original_routes':original_counts,'changes':dict(changed),'examples':examples,'original_spans':len(original),'buckets':{}}
            rng=random.Random(order_seed+'/'+case);sequence=list(paths.items());rng.shuffle(sequence)
            for selected,path in sequence:
                engines=('private','fast');bins=total if selected in ('original','all')else stats[selected]
                def sample(engine,reps):
                    return list(map(int,call(*affinity,runner,engine,str(mode),str(reps),data,path,bits).split()))
                warm={k:sample(k,1)for k in engines}
                assert warm['private'][2:5]==warm['fast'][2:5] and sum(warm['fast'][2:4])==bins['rows'],(case,selected,warm,bins)
                count=1;estimate=warm
                while min(z[0]for z in estimate.values())<50000:
                    count*=8;estimate={k:sample(k,count)for k in engines}
                repeats=max(1,math.ceil(4e6*count/min(z[0]for z in estimate.values())))
                oracles={k:sample(k,repeats)[2:]for k in engines};assert oracles['private'][:3]==oracles['fast'][:3]
                blocks=[]
                for _ in range(13):
                    order=list(engines);rng.shuffle(order);block={}
                    for tag in order+order[::-1]:
                        now=sample(tag,repeats);assert now[2:]==oracles[tag] and min(now[:2])>0
                        pair=block.setdefault(tag,[0,0]);pair[0]+=now[0];pair[1]+=now[1]
                    blocks.append(block)
                record['buckets'][selected]=dict(spans=len(read_index(path)),digest=digest(path),reps=repeats,oracles=oracles,blocks=blocks)
            results[case]=record;save('real-windows',results)
    assert digest(runner)==exec_hash
    return len(results)

