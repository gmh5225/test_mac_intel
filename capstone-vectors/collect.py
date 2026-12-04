from collections import Counter,defaultdict
import hashlib,json,os,subprocess as sp

def collect(r,w,runner,raw,index,bits,width,n,name,group,save,all_costs,reference):
    from costs import parse,events
    key=f'{name}/{width}/{group}'
    for mode in (1,2):
        for api in ('private','fast','capstone'):
            workload=f'{key}/{mode}'
            target=w/'epoch.so';parts=[]
            for repetitions in (1,2):
                out=w/'profile';dump=w/'profile.1'
                cmd=['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no',
                     '--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(out),
                     runner,api,str(mode),str(repetitions),raw,index,str(bits)]
                job=sp.run(cmd,env=dict(os.environ,LD_PRELOAD=str(target)),text=True,capture_output=True,timeout=360)
                if job.returncode:raise RuntimeError(job.stderr[-1500:])
                values=list(map(int,job.stdout.split()))[2:]
                if repetitions==1:assert values==reference[workload][api]
                assert values[:2]==[repetitions*n*width,0]
                parts.append(parse(dump,runner));dump.unlink();out.unlink()
            (a,fa,ea),(b,fb,eb)=parts
            funcs={f:{k:fb[f][k]-fa[f][k] for k in events} for f in fa.keys()|fb.keys()}
            totals={k:b[k]-a[k] for k in events}
            assert all(sum(row[k] for row in funcs.values())==totals[k] for k in events)
            weights={f:z for f,z in sorted(funcs.items(),key=lambda i:-i[1]['Ir']) if any(z.values())}
            edges={f:eb[f]-ea[f] for f in ea.keys()|eb.keys() if eb[f]>ea[f] and any(t in f for t in ('cs_decode_full_insn','X86_getInstruction','printInst','writeSimpleDetail','MCInst_Init','memset'))}
            all_costs[workload+'/'+api]=dict(records=n*width,totals=totals,functions=weights,edges=edges)
            save('profiles',all_costs)

