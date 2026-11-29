import os,random,subprocess as sp
def measure(w,cases,foreign,save):
    labels=['stock','final','next','remain','stop'];layouts=['ab','ba'];modes=[x+'/'+y for x in layouts for y in labels]
    programs={k.rsplit('/',1)[0]:(f,path,guest)for k,(_,f,path,guest)in cases.items()}
    programs.update({row['name']:(w/(row['name']+'.text'),w/(row['name']+'.ranges'),row['arch'])for row in foreign})
    records={};results={}
    for name,(f,src,guest)in programs.items():
        natural=w/(name+'.nat')
        natural.write_text(''.join(row+' -1\n'for row in src.read_text().splitlines()if row))
        def go(tag,action,rg,detail,reps=1,bound=-1):
            layout,which=tag.split('/')
            v=sp.check_output(['setarch',os.uname().machine,'-R',w/('bulk-'+layout),action,guest,f,rg,str(detail),str(reps),str(bound),str(labels.index(which))],text=True)
            if action=='plan':return v.splitlines()
            s=list(map(int,v.split()));assert len(s)==8;return s
        spans=go('ab/stock','plan',natural,0);assert spans and spans==go('ba/stock','plan',natural,0)
        paths={'natural':natural}
        for mark,exact in [('exact',True),('neighbors',False)]:
            path=w/(name+'.'+mark);rows=[s for s in spans if (int(s.split()[3])in (32,83,164))==exact];assert rows;path.write_text('\n'.join(rows)+'\n');paths[mark]=path
        for detail in (0,1):
            for mark,path in paths.items():
                k=f'{name}/{detail}/{mark}';audit={t:go(t,'trace',path,detail)[2:]for t in modes};base=audit['ab/stock'];assert audit['ba/stock']==base
                for t,z in audit.items():
                    assert z[:3]==base[:3] and z[4:]==base[4:] and base[3]-z[3]==(0 if t.endswith('stock')else 2*base[5]),(t,k,z,base)
                records[k]=audit;save('same-records',records)
                warm=go('ab/stock','time',path,detail);reps=max(1,min(150000,round(11000000/max(warm[0],warm[1],1000))))
                gen=random.Random('shared-allocator/'+k);order=list(modes);cycles=[];reference=None
                for _ in range(17):
                    gen.shuffle(order);trial={}
                    for t in order+order[::-1]:
                        s=go(t,'time',path,detail,reps)
                        if reference is None:reference=s[2:]
                        assert s[2:]==reference and min(s[:2])>0;(trial.setdefault(t,[])).append(s[:2])
                    cycles.append({t:[sum(x[i]for x in v)for i in (0,1)]for t,v in trial.items()})
                results[k]=dict(reps=reps,cycles=cycles,check=reference);save('same-times',results)
    assert len(programs)==11 and len(records)==len(results)==66

