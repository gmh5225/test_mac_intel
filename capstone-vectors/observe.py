import math,os,random,subprocess as sp

def measure_all(r,w,cases,save):
    exe=w/'runner';plain=w/'original';prefix=['setarch',os.uname().machine,'-R']
    score={};proof={}
    for name,(mode,blob,spans,bits)in cases.items():
        if not mode:continue
        def visit(bin,tag,n,trace=False):
            arg=tag.partition('+')[0]+('/audit' if trace else '')
            z=sp.run([*prefix,bin,arg,str(mode),str(n),blob,spans,str(bits)],text=True,capture_output=True,check=True)
            v=list(map(int,z.stdout.split()));assert len(v)==6
            parts=z.stderr.split()
            if not trace:assert not parts;return v
            assert len(parts)==3 and parts[0]=='text-records' and int(parts[1])==2*v[2] and n==1
            return v[2:],list(map(int,parts[1:]))
        routes=['capstone','private','fast'];warm={};proof[name]={}
        for tag in routes:
            old=visit(plain,tag,1)
            f,full=visit(exe,tag+'/full',1,True);e,emit=visit(exe,tag+'/emit',1,True)
            assert full==emit and f==old[2:] and e[:-1]==f[:-1] and f[-1]!=e[-1]
            proof[name][tag]=dict(full=f,emit=e,all_text_digest=full)
            for method in ('full','emit'):
                label=tag+'/'+method
                v=visit(exe,label,1);assert v[2:]==(f if method=='full'else e)
                warm[label]=v
        assert all(v[2:5]==old[2:5] for v in warm.values())
        save('record-checks',proof)
        tags=[k+a for k in warm for a in ('','+copy')];n=max(1,math.ceil(15e6/min(z[0]for z in warm.values())))
        checks={k:visit(exe,k,n)[2:]for k in warm};order=tags.copy();blocks=[];rng=random.Random('output-use/'+name)
        for i in range(17):
            rng.shuffle(order);b={}
            for k in order+order[::-1]:
                v=visit(exe,k,n);assert v[2:]==checks[k.partition('+')[0]]
                tm=b.setdefault(k,[0,0]);tm[0]+=v[0];tm[1]+=v[1]
            blocks.append(b)
        score[name]=dict(attempts=sum(old[2:4]),reps=n,checks=checks,blocks=blocks);save('times',score)
    assert len(score)==12

