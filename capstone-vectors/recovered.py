import math,os,random,statistics,subprocess as sp
def measure(r,w,programs,m,save):
    _,file,_,bits=programs['libssl3t64-amd64/1'];rows=m['provenance']['libssl3t64-amd64']['excluded_incompatible_extents'];assert len(rows)==6
    ext=w/'restored.tsv';ext.write_text(''.join('%d %d %d\n'%tuple(v[:3])for v in rows));assert sum(v[1] for v in rows)==19594
    def natural(stage,route,mode,reps):return list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',w/('x86-'+stage),route,str(mode),str(reps),file,ext,str(bits)],text=True).split()))
    audits={};records={}
    for tag in ('base','lane','word'):
        vals=[list(map(int,line.split())) for line in sp.check_output([w/('x86-'+tag),'audit','0','1',file,ext,str(bits)],text=True).splitlines()]
        assert len(vals)==6 and all((v[1]==v[5] and v[3]==v[4])==(tag!='base')for v in vals)
        audits[tag]=vals
    for route in ('public','fixed'):
        out=sp.check_output([w/('records-'+route),w/'lane.so',w/'word.so',file,ext,str(bits)],text=True)
        vals=[list(map(int,v.split())) for v in out.splitlines()]
        assert len(vals)==4 and all(v==vals[0]for v in vals)
        records[route]=vals
    results={}
    for mode in (0,1,2):
        labels={'lane':('lane','private'),'word':('word','private'),'public-lane':('lane','capstone'),'public-word':('word','capstone'),'iced':('word','iced')}
        if mode:labels['fast']=('word','fast')
        def run(t,n):return natural(*labels[t],mode,n)
        one={t:run(t,1) for t in labels}
        assert all(v[2:4]==[3277,0]and v[4]==one['word'][4] for v in one.values())
        reps=max(1,math.ceil(15e6/min(v[0]for v in one.values())))
        checks={k:run(k,reps)[2:]for k in labels};rng=random.Random(289+mode);keys=list(labels);blocks=[]
        for i in range(17):
            rng.shuffle(keys);b={}
            for tag in keys+keys[::-1]:
                z=run(tag,reps);assert z[2:]==checks[tag];pair=b.setdefault(tag,[0,0]);pair[0]+=z[0];pair[1]+=z[1]
            blocks.append(b)
        results[str(mode)]=dict(blocks=blocks,checks=checks,reps=reps,once=one)
    save('recovered-functions',dict(audits=audits,records=records,performance=results))

