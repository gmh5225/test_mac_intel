import math,os,random,statistics,subprocess as sp

def measure(w,cases,save):
    results={}
    for name in ('putty-32-0.85','putty-64-0.85','libmvec-amd64'):
        _,blob,ext,bits=cases[name+'/2']
        for chunk in (1,16,256,65536):
            def visit(tag,reps):
                val=list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',w/('life-'+tag),str(chunk),str(bits),str(reps),blob,ext],text=True).split()))
                assert len(val)==6 and min(val[:2])>0 and val[-1]==(val[2]+val[3]+chunk-1)//chunk
                return val
            order=['base','lane','word'];warm=[visit(t,1) for t in order]
            assert all(v[2:]==warm[0][2:] for v in warm)
            reps=max(1,math.ceil(15e6/min(v[0] for v in warm)));expected=visit('lane',reps)[2:]
            rows=[];rng=random.Random('record-lifetime/'+name+str(chunk))
            for i in range(17):
                rng.shuffle(order);block={}
                for t in order+order[::-1]:
                    v=visit(t,reps);assert v[2:]==expected
                    z=block.setdefault(t,[0,0]);z[0]+=v[0];z[1]+=v[1]
                rows.append(block)
            results[name+'/'+str(chunk)]=dict(cycles=rows,reps=reps,result=expected)
            save('lifetimes',results)
