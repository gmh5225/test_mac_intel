from pathlib import Path
import json,os,random,statistics,subprocess as sp
def time_arrays(w,cases,foreign,save):
    programs={k.rsplit('/',1)[0]:(f,path,guest)for k,(_,f,path,guest)in cases.items()}
    programs.update({row['name']:(w/(row['name']+'.text'),w/(row['name']+'.ranges'),row['arch'])for row in foreign})
    results={};records={};guards={};labels=('stock','checked','closed');modes=[(l,k)for l in ('ab','ba')for k in labels]
    for name,(file,src,guest)in programs.items():
        nat=w/(name+'.nat');nat.write_text(''.join(row+' -1\n'for row in src.read_text().splitlines()if row))
        def go(layout,k,op,path,detail,n=1):
            z=sp.check_output(['setarch',os.uname().machine,'-R',w/('bulk-'+layout),op,guest,file,path,str(detail),str(n),'-1',str(labels.index(k))],text=True)
            if op=='plan':return z.splitlines()
            return list(map(int,z.split()))
        if guest in ('32','64'):
            for scene in (0,1,2,3,4,5):
                rows={}
                for l in ('ab','ba'):
                    rows[l]=list(map(int,sp.check_output([w/('audit-'+l),guest,str(scene),file,src],text=True).split()))
                assert rows['ab']==rows['ba'] and rows['ab'][2]==0
                guards[name+'/'+str(scene)]=rows
            save('array-fields',guards)
        all_rows=go('ab','stock','plan',nat,0);assert all_rows and all_rows==go('ba','stock','plan',nat,0)
        slices=w/(name+'.slice');slices.write_text('\n'.join(all_rows)+'\n')
        for detail in (0,1):
            for mark,path in [('natural',nat),('slices',slices)]:
                k=f'{name}/{detail}/{mark}';records[k]={}
                for op in ('plain-trace','trace'):
                    checks={l+'/'+a:go(l,a,op,path,detail)[2:]for l,a in modes}
                    assert len({tuple(v)for v in checks.values()})==1,(k,op,checks)
                    records[k][op]=checks['ab/stock']
                save('array-bulk-records',records)
                warm=go('ab','stock','time',path,detail)
                reps=max(1,min(150000,round(10000000/max(warm[0],warm[1],1000))))
                rng=random.Random('builtin-array/'+k);order=list(modes);cycles=[];reference=None
                for _ in range(17):
                    rng.shuffle(order);trial={}
                    for l,a in order+order[::-1]:
                        s=go(l,a,'time',path,detail,reps)
                        if reference is None:reference=s[2:]
                        assert s[2:]==reference and min(s[:2])>0
                        item=trial.setdefault(l+'/'+a,[0,0]);item[0]+=s[0];item[1]+=s[1]
                    cycles.append(trial)
                results[k]=dict(reps=reps,cycles=cycles,check=reference);save('array-bulk-times',results)
    assert len(programs)==11 and len(records)==len(results)==44 and len(guards)==36
