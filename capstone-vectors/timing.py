import math,random,statistics,subprocess as sp
def measure(w,samples,save):
    out={};rng=random.Random(497131)
    for name in samples:
        for mode in (0,1,2):
            tags=['base','candidate','base+copy','candidate+copy'];procs={}
            def visit(t,n):
                proc=procs[t];proc.stdin.write(str(n)+'\n');proc.stdin.flush();v=list(map(int,proc.stdout.readline().split()));assert len(v)==6,(name,mode,t,n,v,proc.poll());return v
            try:
                order=tags[:];rng.shuffle(order)
                for t in order:
                    procs[t]=sp.Popen([str(w/('bench-'+t.split('+')[0])),'arm64',str(w/(name+'.text')),str(mode),'1'],text=True,stdin=sp.PIPE,stdout=sp.PIPE)
                cold={t:visit(t,2)for t in tags};assert all(x[2:]==cold['base'][2:]for x in cold.values())
                n=max(2,math.ceil(24e6/min(max(1,x[0])for x in cold.values()))*2)
                warm={t:visit(t,n)for t in tags};checks=warm['base'][2:];assert all(x[2:]==checks for x in warm.values())
                blocks=[]
                for _ in range(21):
                    rng.shuffle(order);v={}
                    for t in order+order[::-1]:
                        costs=visit(t,n);assert costs[2:]==checks;slot=v.setdefault(t,[0,0]);slot[0]+=costs[0];slot[1]+=costs[1]
                    blocks.append(v)
                ratios={}
                for a in ('base','base+copy'):
                    for b in ('candidate','candidate+copy'):
                        ratios[a+'/'+b]=[]
                        for i in (0,1):
                            v=sorted(q[a][i]/q[b][i] for q in blocks);ratios[a+'/'+b].append([v[10],v[5],v[-6]])
                bounds=[q for c in ratios.values()for q in c]
                out[name+'/'+str(mode)]=dict(ratios=ratios,repetitions=n,checks=checks,blocks=blocks,direction=1 if all(q[1]>1 for q in bounds) else -1 if all(q[2]<1 for q in bounds) else 0)
                save('local-pairs',out)
            finally:
                for p in procs.values():
                    p.stdin.close();p.wait(timeout=15);p.stdout.close()
    save('local-result',dict(complete=True,gains=[k for k,v in out.items()if v['direction']==1],losses=[k for k,v in out.items()if v['direction']==-1],method='Four independent resident static executables on the native machine, randomized mirrored process order, process CPU and wall time, two baseline and two candidate launches, 21 paired blocks and 24ms warm intervals.'))

