import math,os,random,subprocess as sp
def measure(w,cases,foreign,save):
    clients={}
    for k,(mode,blob,ext,bits) in cases.items():
        if mode==2:
            for route in ('private','capstone'):
                clients[route+'/'+k]=[w/'x86',route,'2',None,blob,ext,str(bits)]
    for f in foreign:
        clients['foreign/'+f['name']+'/2']=[w/'foreign',f['arch'],w/(f['name']+'.text'),'2',None]
    assert len(clients)==17
    rows={};addresses={}
    positions={'usual':-1,'0':0,'16':16,'32':32,'48':48,'64':64,'96':96,'0-copy':0,'32-copy':32}
    for name,cmd in clients.items():
        def visit(t,reps,trace=False):
            pos=positions[t];env=dict(os.environ,DETAIL_POSITION=str(pos))
            if trace:env['DETAIL_TRACE']='1'
            arg=[str(reps) if a is None else a for a in cmd]
            x=sp.run(['setarch',os.uname().machine,'-R',*arg],env=env,text=True,capture_output=True,check=True)
            val=list(map(int,x.stdout.split()));assert len(val)==6 and min(val[:2])>0
            if trace:
                ptr=list(map(int,x.stderr.split()));assert len(ptr)==5 and all(ptr) and ptr[3]%128==0
                assert ptr[4]==(ptr[3]+pos if pos>=0 else ptr[2])
                return val,ptr
            assert not x.stderr
            return val
        warm={t:visit(t,1,True)for t in positions}
        assert len({tuple(p[:4])for v,p in warm.values()})==1 and len({tuple(v[2:])for v,p in warm.values()})==1
        addresses[name]={t:p for t,(v,p) in warm.items()};save('addresses',addresses)
        reps=max(1,math.ceil(12e6/min(v[0]for v,p in warm.values())));expected=visit('usual',reps)[2:]
        order=list(positions);rng=random.Random('detail-placement/'+name);blocks=[]
        for _ in range(35):
            rng.shuffle(order);row={}
            for t in order+order[::-1]:
                v=visit(t,reps);assert v[2:]==expected,(name,t,v,expected)
                a=row.setdefault(t,[0,0]);a[0]+=v[0];a[1]+=v[1]
            blocks.append(row)
        rows[name]=dict(reps=reps,result=expected,cycles=blocks);save('position-times',rows)
        print('Verified',name,len(rows),flush=True)

