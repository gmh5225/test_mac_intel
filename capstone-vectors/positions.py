import math,os,random,subprocess as sp

def measure(w,cases,foreign,save):
    clients={}
    for name in ('putty-64-0.85','putty-32-0.85','libmvec-amd64','libssl3t64-amd64'):
        key=name+'/2';mode,blob,ext,bits=cases[key]
        for route in ('private','capstone'):
            clients[route+'/'+key]=[w/'x86',route,'2',None,blob,ext,str(bits)]
    for f in foreign:
        clients['foreign/'+f['name']+'/2']=[w/'foreign',f['arch'],w/(f['name']+'.text'),'2',None]
    conditions={'lib00':('0','00'),'lib32':('0','32'),'fixed00':('1','00'),'fixed32':('1','32')}
    assert len(clients)==13
    results={};addresses={}
    for name,cmd in clients.items():
        def visit(t,reps,trace=False):
            kind,pos=conditions[t]
            env=dict(os.environ,DETAIL_POSITION=pos,CLEAR_KIND=kind)
            if trace:env['DETAIL_TRACE']='1'
            arg=[str(reps) if a is None else a for a in cmd]
            x=sp.run(['setarch',os.uname().machine,'-R',*arg],env=env,text=True,capture_output=True,check=True)
            val=list(map(int,x.stdout.split()))
            assert len(val)==6 and min(val[:2])>0
            if trace:
                loc=list(map(int,x.stderr.split()));assert len(loc)==7 and loc[3]%128==0 and loc[4]==loc[3]+int(pos)
                assert loc[6]==int(kind)*loc[5] and (loc[5]>0 or name.startswith('foreign/')),(name,loc)
                return val,loc
            assert not x.stderr
            return val
        warm={t:visit(t,1,True) for t in conditions}
        assert len({tuple(loc[:4]) for val,loc in warm.values()})==1
        assert len({(tuple(val[2:]),loc[5]) for val,loc in warm.values()})==1
        addresses[name]={t:loc for t,(val,loc) in warm.items()};save('addresses',addresses)
        reps=max(1,math.ceil(18e6/min(val[0] for val,loc in warm.values())))
        expected=visit('lib00',reps)[2:];rows=[];order=list(conditions);rng=random.Random('clear-method/'+name)
        for _ in range(35):
            rng.shuffle(order);row={}
            for t in order+order[::-1]:
                v=visit(t,reps);assert v[2:]==expected
                z=row.setdefault(t,[0,0]);z[0]+=v[0];z[1]+=v[1]
            rows.append(row)
        results[name]=dict(reps=reps,result=expected,cycles=rows);save('clear-times',results)
        print('Verified',name,len(results),flush=True)
