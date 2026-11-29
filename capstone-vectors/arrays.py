import os,hashlib,json,random,statistics,subprocess as sp

def check(w,cases,foreign,save):
    from fixed_program import FixedProgram
    program=FixedProgram(w,"bulk",save)
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    programs={key.rsplit('/',1)[0]:(f,path,guest)for key,(_,f,path,guest)in cases.items()}
    programs.update({z['name']:(w/(z['name']+'.text'),w/(z['name']+'.ranges'),z['arch'])for z in foreign})
    tags=['base','minimal','fixed'];rows={};plans={};comparisons={};windows={}
    for name,(f,original,guest)in programs.items():
        natural=w/(name+'.natural')
        nat=[s+' -1' for s in original.read_text().splitlines()if s.strip()]
        assert nat
        natural.write_text('\n'.join(nat)+'\n')
        def invoke(tag,action,path,detail,reps=1,limit=-1):
            raw=sp.check_output(['setarch',os.uname().machine,'-R',program.select(tag),action,guest,f,path,str(detail),str(reps),str(limit)],text=True)
            if action=='plan':return raw
            vals=list(map(int,raw.split()));assert len(vals)==8;return vals
        plan=[invoke(t,'plan',natural,0)for t in tags]
        assert plan[0]==plan[1]==plan[2];windows[name]=ws=plan[0].splitlines();assert ws
        sizes={int(s.split()[3])for s in ws};assert {31,32,33}<=sizes
        natural_sample=nat if len(nat)<=64 else [nat[i*len(nat)//64]for i in range(64)]
        def put(tag,lines):
            p=w/(name+'.'+tag);p.write_text('\n'.join(lines)+'\n');return p
        exact=put('exact',[s for s in ws if int(s.split()[3])in (32,83,164)])
        nearby=put('neighbors',[s for s in ws if int(s.split()[3])not in (32,83,164)])
        sample=put('ordinary-sample',natural_sample)
        plans[name]=dict(text=sha(f),natural=sha(natural),extents=len(nat),timed_natural=len(nat),width_counts={str(n):sum(int(s.split()[3])==n for s in ws)for n in sorted(sizes)},guest=guest)
        for detail in (0,1):
            key=f'{name}/{detail}';audit=rows[key]={}
            for tag,path in [('natural',natural),('exact',exact),('neighbors',nearby)]:
                z={t:invoke(t,'trace',path,detail)[2:]for t in tags};audit[tag]=z
                save('bulk-records',rows)
                a=z['base'];assert a==z['minimal']==z['fixed']and a[4]==0,(key,tag,z)
                if tag=='exact':assert a[5]==len(path.read_text().splitlines())
                if tag=='neighbors':assert a[5]==0
            errors={}
            for n in (32,83,164):
                if not {n,n+1}<=sizes:continue
                for k in (n,n+1):
                    p=put('fail-one',[next(s for s in ws if int(s.split()[3])==k)])
                    z={t:invoke(t,'trace',p,detail,limit=n)[2:]for t in tags}
                    assert z['minimal']==z['base']==z['fixed'] and z['base'][4]==1,(key,n,k,z)
                    errors[str(n)+'/'+str(k)]=z
            audit['bounded']=errors
            for label,path in [('natural',natural),('exact',exact),('neighbors',nearby)]:
                sample0=invoke('base','time',path,detail)
                reps=max(1,min(150000,round(15000000/max(sample0[0],sample0[1],1000))))
                key2=f'{key}/{label}'
                cycles=[];template=None
                gen=random.Random(key2)
                for i in range(17):
                    order=tags+[t+'-copy'for t in tags];gen.shuffle(order)
                    pair={}
                    for t in order+order[::-1]:
                        z=invoke(t,'time',path,detail,reps)
                        if template is None:template=z[2:]
                        assert z[2:]==template and min(z[:2])>0,(key2,t,z,template)
                        pair.setdefault(t,[]).append(z[:2])
                    cycles.append({t:[(v[0][j]+v[1][j])/2 for j in range(2)]for t,v in pair.items()})
                comparisons[key2]=dict(reps=reps,checks=template,cycles=cycles)
        save('bulk-windows',windows);save('bulk-plans',plans);save('bulk-records',rows);save('bulk-times',comparisons)
    assert len(programs)==12 and len(rows)==24 and len(comparisons)==72
    from whole import compare as replay_all
    replay_all(w,programs,save)


    from path_study import run
    run(w,programs,save)
