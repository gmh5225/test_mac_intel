from pathlib import Path
import collections,hashlib,math,os,random,subprocess as sp
WIDTH=64
def rows(p):
    with p.open() as f:
        for line in f:
            address,length,op,stage,mnemonic=line.rstrip().split(maxsplit=4)
            yield int(address),int(length),int(op),stage,mnemonic
def cut_ranges(spans,routes):
    chunks=[];records=iter(routes)
    for begin,length,ip in spans:
        offset=0;start=0;count=0;last_bad=-WIDTH
        while offset<length:
            addr,n,op,stage,_=next(records)
            assert addr==ip+offset and (n==0)==(stage=='I') and (op==0)==(stage=='I')
            offset+=n or 1;count+=1
            if stage=='I':last_bad=count
            if (count>=WIDTH and count-last_bad>=15) or offset==length:
                chunks.append((begin+start,offset-start,ip+start,count));start=offset;count=0;last_bad=-WIDTH
        assert start==offset==length
    assert next(records,None) is None
    return chunks
def write_spans(path,spans):path.write_text(''.join('%d %d %d\n'%tuple(v[:3]) for v in spans))
def visit(r,w,cases,save):
    results={};exe=w/'runner';clean=hashlib.sha256(exe.read_bytes()).hexdigest()
    def get(*args):return sp.check_output(args,text=True)
    for name,(mode,data,spans,bits) in cases.items():
        if not mode:continue
        orig=[tuple(map(int,z.split()))for z in spans.read_text().splitlines()]
        labels=w/'old.labels';clabel=w/'cut.labels'
        sp.run([w/'label',bits,str(mode),data,spans,labels],check=True)
        cuts=cut_ranges(orig,rows(labels));cutfile=w/'cut.tsv';write_spans(cutfile,cuts)
        sp.run([w/'label',bits,str(mode),data,cutfile,clabel],check=True)
        groups=collections.defaultdict(list);examples={};counts=collections.Counter();codes=collections.Counter()
        family=collections.defaultdict(collections.Counter);samples={};blob=data.read_bytes()
        before=iter(rows(labels));after=iter(rows(clabel));changes=0;invalid=0
        for v in cuts:
            st=collections.Counter()
            pos=v[0]
            for _ in range(v[3]):
                a,b=next(before),next(after);assert a[:3]==b[:3] and a[4]==b[4]
                changes+=a[3]!=b[3];st[b[3]]+=1
                family[a[3]][a[4]]+=1;samples.setdefault((a[3],a[4]),[a[0],blob[pos:pos+a[1]].hex()]);pos+=a[1] or 1
            assert pos==v[0]+v[1]
            if v[3]!=WIDTH or st['I']:key='tails-or-invalid'
            else:
                generic=sum(st['G'+str(i)]for i in range(4))
                if not generic:key='fixed-only'
                elif generic<=4:key='few-canonical'
                elif 2*st['G0']>generic:key='canonical-mostly-no-plan'
                elif 2*st['G2']>generic:key='canonical-mostly-vector-rejected'
                elif 2*st['G1']>generic:key='canonical-mostly-scalar-rejected'
                else:key='canonical-mixed'
            groups[key].append(v);counts[key]+=v[3];invalid+=st['I']
            codes.update(st);examples.setdefault(key,collections.Counter()).update(st)
        assert next(before,None) is None and next(after,None) is None
        audit=[list(map(int,line.split()))for line in get(exe,'audit','0','1',data,cutfile,bits).splitlines()]
        assert len(audit)==len(cuts) and all(tuple(x[:3])==v[:3] and x[3]==x[4]==v[3] and x[5]==v[1]for x,v in zip(audit,cuts))
        tables={'whole':spans,'all-cuts':cutfile}
        for k,vs in groups.items():
            if k=='tails-or-invalid' or counts[k]<512:continue
            tables[k]=w/(k+'.tsv');write_spans(tables[k],vs)
        per={};control={}
        for key,path in tables.items():
            def timed(tag,n):
                cmd=['setarch',os.uname().machine,'-R',exe,tag.split('+')[0],str(mode),str(n),data,path,bits]
                return list(map(int,get(*cmd).split()))
            tags=['private','fast','private+copy','fast+copy']
            warm={t:timed(t,1)for t in tags}
            assert all(len(v)==6 and v[2:5]==warm['private'][2:5]for v in warm.values())
            if key in ('whole','all-cuts'):
                assert sum(warm['private'][2:4])==sum(counts.values()) and warm['private'][3]==invalid
                control[key]={t:warm[t][2:4]+warm[t][5:] for t in tags}
            else:assert warm['private'][2]==counts[key] and not warm['private'][3]
            reps=max(1,math.ceil(5e6/min(v[0]for v in warm.values())))
            signatures={t:timed(t,reps)[2:]for t in tags}
            assert signatures['private']==signatures['private+copy'] and signatures['fast']==signatures['fast+copy'] and signatures['private'][:3]==signatures['fast'][:3]
            rng=random.Random('windows'+name+key);blocks=[]
            for i in range(13):
                rng.shuffle(tags);block={}
                for tag in [*tags,*reversed(tags)]:
                    obs=timed(tag,reps);assert obs[2:]==signatures[tag]
                    prev=block.setdefault(tag,[0,0]);prev[0]+=obs[0];prev[1]+=obs[1]
                blocks.append(block)
            per[key]=dict(records=sum(warm['private'][2:4]),spans=len(path.read_text().splitlines()),reps=reps,blocks=blocks,checks=signatures)
        assert control['whole']==control['all-cuts']
        results[name]=dict(parts=per,plan_mnemonics={stage:dict(count=sum(c.values()),top=[(key,n,samples[stage,key])for key,n in c.most_common(40)])for stage,c in family.items()},groups={k:dict(z)for k,z in examples.items()},measured={k:counts[k]for k in tables if k in counts},unchanged_records=sum(counts.values()),cuts=len(cuts),source_spans=len(orig),changed_route=changes,windows=WIDTH,control=control)
        save('intact-windows',results)
    assert len(results)==12 and hashlib.sha256(exe.read_bytes()).hexdigest()==clean

