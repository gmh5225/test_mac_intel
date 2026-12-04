import hashlib,json,math,os,random,subprocess as sp
from fixed_program import FixedProgram
def measure(r,w,save,host):
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    reader=FixedProgram(w,'options',save);tags=[s+c for s in ('base','entry','records') for c in ('','-copy')]
    data=json.loads((r/'embench-programs.json').read_bytes());records={};times={};inputs={}
    for key,item in data.items():
        expected=item['expected'];raw=bytes.fromhex(item['raw']);assert hashlib.sha256(raw).hexdigest()==expected['function_bytes_sha256']
        label=key.replace('/','-');path=w/(label+'.bin');path.write_bytes(raw);inputs[key]=expected
        target='rv32-corev' if expected['vendor'] else 'rv32'
        for mode in (0,1,2,6):
            k=label+'/'+str(mode)
            def visit(tag,reps):
                row=list(map(int,sp.check_output(['setarch',host,'-R',reader.select(tag),target,path,str(mode),str(reps),'0'],text=True).split()))
                assert len(row)==6 and row[2:4]==[reps*expected['instructions'],0] and row[0]>0 and row[1]>0,row
                return row
            first={tag:visit(tag,1) for tag in tags};assert len({tuple(row[2:]) for row in first.values()})==1
            records[k]=first['base'][2:];n=max(1,math.ceil(7e6/min(row[0] for row in first.values())))
            want=visit('base',n)[2:];rng=random.Random(k+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']);blocks=[]
            for _ in range(19):
                rng.shuffle(tags);block={}
                for tag in tags+tags[::-1]:
                    x=visit(tag,n);assert x[2:]==want
                    v=block.setdefault(tag,[0,0]);v[0]+=x[0];v[1]+=x[1]
                blocks.append(block)
            times[k]=dict(reps=n,blocks=blocks,checksum=want);save('timings',times)
    save('inputs',inputs);save('observations',records)
