"""Select intact contiguous runs by the actual public/private path of every instruction in the release."""
from pathlib import Path
import collections,hashlib,json,subprocess as sp
from counter import profile
def read_labels(path):
    for row in path.read_text().splitlines():
        a,n,op,kind=row.split()
        yield int(a),int(n),int(op),kind
def inspect(r,w,cases,save):
    def call(*a):return sp.check_output(a,text=True)
    exe=w/'runner';tracer=w/'label';results={};census={};fp=hashlib.sha256(exe.read_bytes()).hexdigest()
    for key,(mode,data,ranges,bits) in cases.items():
        if not mode or key.split('/')[0]not in ('putty-32-0.85','libmvec-amd64','openssl-expanded','putty-complete'):continue
        path=w/'original';call(tracer,bits,str(mode),data,ranges,path);obs=iter(read_labels(path))
        groups={'bypass':[],'mixed':[]};pop=collections.Counter()
        for item in ranges.read_text().splitlines():
            off,n,addr=map(int,item.split());batch=[]
            while n:
                orig=next(obs);a,size,opcode,k=orig;length=size or 1
                assert a==addr and 0<length<=n;pop[k]+=1
                batch.append((off,orig));off+=length;n-=length;addr+=length
                if len(batch)!=32:continue
                group=collections.Counter(row[1][3]for row in batch)
                which='bypass' if group['B']==32 else 'mixed' if group['G']>=3 and not group['I']else None
                if which:
                    first=batch[0][0];groups[which].append(((first,off-first,batch[0][1][0]),tuple(row[1]for row in batch)))
                batch=[]
        assert next(obs,None)is None and set(pop)<={'B','G','I'}
        census[key]=dict(population=pop,eligible={k:len(v) for k,v in groups.items()})
        count=min(24,*map(len,groups.values()));assert count>=8,(key,count,census[key])
        for which,all_rows in groups.items():
            spans=[all_rows[(2*i+1)*len(all_rows)//(count*2)]for i in range(count)]
            path=w/'selected.tsv';path.write_text(''.join('%d %d %d\n'%row for row,_ in spans))
            check=w/'labels';call(tracer,bits,str(mode),data,path,check)
            expected=[row for _,lst in spans for row in lst];assert list(read_labels(check))==expected
            audit=[list(map(int,l.split()))for l in call(exe,'audit','0','1',data,path,bits).splitlines()]
            assert len(audit)==count and all(z[3]==z[4]==32 and z[1]==z[5]for z in audit)
            stages=collections.Counter(row[3]for row in expected);digest=hashlib.sha256(path.read_bytes()).hexdigest();checks=[];profiles={}
            for engine in ('capstone','private','fast'):
                args=[exe,engine,str(mode),'1',data,path,bits];direct=list(map(int,call(*args).split()))[2:]
                fp0=w/'epoch';traced=list(map(int,call('valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=no','--dump-line=yes','--compress-pos=no','--compress-strings=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(fp0),'--log-file='+str(w/'vg.log'),*args).split()))[2:]
                assert direct==traced and direct[0]==32*count and direct[1]==0,(key,which,engine,direct,traced)
                checks.append(direct[:3]);dumps=list(w.glob(fp0.name+'*'))
                epoch,=[f for f in dumps if 'Client Request: measure' in f.read_text(errors='replace')];profiles[engine]=profile(epoch)
                for f in dumps:f.unlink()
            assert checks.count(checks[0])==3
            results[key+'/'+which]=dict(stages=stages,windows=[list(v)for v,_ in spans],span_sha=digest,records=count*32,checks=checks[0],profiles=profiles)
        save('work',results);save('population',census)
    assert len(results)==16 and hashlib.sha256(exe.read_bytes()).hexdigest()==fp
