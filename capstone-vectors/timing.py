import math,random,statistics,subprocess as sp
def measure(w,samples,save):
    def visit(program,mode,tag,n):
        v=list(map(int,sp.check_output([w/('bench-'+tag.split('+')[0]),'arm64',w/(program+'.text'),str(mode),str(n)],text=True).split()))
        assert len(v)==6
        return v
    results={};rng=random.Random(204126)
    for prog in samples:
        for mode in (0,1,2):
            k=prog+'/'+str(mode)
            warm=visit(prog,mode,'base',1)
            n=max(1,math.ceil(8e6/max(1,warm[0])))
            expected=visit(prog,mode,'base',n)[2:]
            stack=[]
            for i in range(17):
                tags=['base','candidate','base+copy','candidate+copy'];rng.shuffle(tags);row={}
                for tag in tags+tags[::-1]:
                    v=visit(prog,mode,tag,n)
                    assert v[2:]==expected,(k,tag)
                    clock=row.setdefault(tag,[0,0]);clock[0]+=v[0];clock[1]+=v[1]
                stack.append(row)
            ratios={}
            for a in ['base','base+copy']:
                for b in ['candidate','candidate+copy']:
                    bounds=[]
                    for j in [0,1]:
                        v=sorted(z[a][j]/z[b][j] for z in stack);bounds.append([v[8],v[3],v[-4]])
                    ratios[a+'/'+b]=bounds
            all_bounds=[pair for x in ratios.values()for pair in x]
            results[k]=dict(repetitions=n,checks=expected,ratios=ratios,blocks=stack,
                direction=1 if min(v[1] for v in all_bounds)>1 else -1 if max(v[2]for v in all_bounds)<1 else 0)
            save('local-pairs',results)
    save('local-result',dict(complete=True,program_modes=len(results),gains=[k for k,v in results.items()if v['direction']==1],losses=[k for k,v in results.items()if v['direction']==-1],method='Single Apple Silicon machine. Mirrored randomized blocks measure both process CPU and wall time on natural static links. Replicas run the same respective executable.'))

