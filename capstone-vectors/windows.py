import hashlib,math,os,random,subprocess as sp
def measure(w,cases,save):
    plans={};times={}
    programs={name.rsplit('/',1)[0]:(f,rg,bits)for name,(_,f,rg,bits)in cases.items()}
    prefix=['setarch',os.uname().machine,'-R']
    for name,(file,ranges,bits)in programs.items():
        previous=None
        for detail in (0,1):
            key=name+'/'+str(detail+1);family=w/'family.tsv'
            def census(path):return [list(map(int,l.split()))for l in sp.check_output([w/'census',bits,str(detail),'128',file,path,family],text=True).splitlines()]
            rows=census(ranges);assert rows
            def write(p,z):p.write_text(''.join('%d %d %d\n'%tuple(row[:3])for row in z))
            part=w/'segmented.tsv';write(part,rows);assert census(part)==rows,(key,'segmentation changed a record, boundary or decoder path')
            shape=[r[:7]for r in rows]
            if previous is not None:assert previous==shape,(key,'detail changes the decoder path')
            previous=shape
            names=sorted([line.split('\t',1)for line in family.read_text().splitlines()],key=lambda a:(-int(a[0]),a[1]))
            if detail:assert sum(int(a[0])for a in names)==sum(r[4]for r in rows)-sum(r[6]for r in rows),(key,'not all invalid records used the full decoder')
            groups={}
            for a in rows:
                n,full=a[3:5];bucket='short' if n!=128 else 'zero' if not full else 'upto10' if 10*full<=n else 'upto25' if 4*full<=n else 'above25'
                groups.setdefault(bucket,[]).append(a)
            plans[key]=dict(hash=hashlib.sha256(part.read_bytes()).hexdigest(),buckets={k:[len(g),*[sum(r[i]for r in g) for i in (3,4,5,6)]]for k,g in groups.items()},families=names[:45],segmented_records_equal=True)
            save('route-windows',plans)
            for label,g in groups.items():
                path=w/'bucket.tsv';write(path,g)
                def call(tag,n):
                    engine=tag.removesuffix('-copy');v=sp.check_output(prefix+[w/'runner',engine,str(detail+1),str(n),file,path,bits],text=True)
                    z=list(map(int,v.split()));assert len(z)==6 and min(z[:2])>0;return z
                a=[list(map(int,l.split()))for l in sp.check_output([w/'runner','audit','0','1',file,path,bits],text=True).splitlines()]
                assert len(a)==len(g) and all(row[:3]==win[:3] and row[1]==row[5]and row[3]==row[4]==win[3]for row,win in zip(a,g))
                tags=['private','fast','iced','capstone','private-copy','fast-copy'];one={t:call(t,1)for t in tags}
                assert all(v[2:5]==one['private'][2:5]and v[3]==sum(r[6]for r in g) and v[2]+v[3]==sum(r[3]for r in g)for v in one.values())
                reps=max(1,math.ceil(9000000/min(v[0] for v in one.values())));ref={t:call(t,reps)[2:]for t in tags};rng=random.Random(key+'/'+label);blocks=[]
                for _ in range(17):
                    rng.shuffle(tags);pair={}
                    for t in tags+tags[::-1]:
                        v=call(t,reps);assert v[2:]==ref[t];z=pair.setdefault(t,[0,0]);z[0]+=v[0];z[1]+=v[1]
                    blocks.append(pair)
                times[key+'/'+label]=dict(reps=reps,once=one,cycles=blocks);save('stratified-times',times)

