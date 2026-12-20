"""Measure cold SDK views in their own process. Then deliberately vary prior work."""
from pathlib import Path
import os,sys,time,subprocess as sp,json,resource,platform,random,statistics,hashlib,ctypes as c
root=Path(__file__).resolve().parent
linux=sys.platform=='linux'
def resident():
    u=resource.getrusage(resource.RUSAGE_SELF)
    ret=[u.ru_minflt,u.ru_majflt,u.ru_maxrss]
    if linux:
        ret.append(int(Path('/proc/self/statm').read_text().split()[1]))
        ret.extend(list(mi().values()))
    return ret
if sys.argv[1]=='run':
    tag,libfile,dirfile,series=sys.argv[2:]
    if linux:
        class Mall(c.Structure):
            _fields_=[(f,c.c_size_t)for f in ('arena','ordblks','smblks','hblks','hblkhd','usmblks','fsmblks','uordblks','fordblks','keepcost')]
        info=c.CDLL(None).mallinfo2
        info.restype=Mall
        def mi():
            x=info()
            return {k:getattr(x,k)for k in ['arena','hblkhd','uordblks','fordblks']}
    sys.argv=['compare.py',libfile,dirfile,'pagesmeasure']
    exec((root/'compare.py').read_text().split('for name,sample in samples.items():')[0])
    if linux:
        paths={line.split(None,5)[5] for line in Path('/proc/self/maps').read_text().splitlines()if libfile in line}
        assert paths=={libfile},paths
    else:
        dyld=c.CDLL(None)
        dyld._dyld_get_image_name.restype=c.c_char_p
        loaded={dyld._dyld_get_image_name(x)for x in range(dyld._dyld_image_count())}
        assert os.fsencode(libfile)in loaded
    result={}
    for name in series.split(','):
        session=make()
        assert session
        sample=samples[name]
        try:
            assert load(session,os.fsencode(folder/(name+sample['extension'])))==1
            start=entry_addr(session)
            num=func_count(session)
            addr=targets.get(name,start)
            if not addr and num>0:addr=func_entry(session,num//2)
            assert addr,(name,start,num)
            before=resident()
            data,times=read(page,(session,addr,0,2048,7))
            after=resident()
            f=facts(data)
            assert data and not f['error'],(name,f)
            # leave earlier documents and SDK sessions out of this result
            result[name]=dict(t=times,before=before,after=after,digest=f['sha256'],n=f['rows'],size=len(data))
            if name=='arm64-ls':
                hot={}
                for flags in (0,7):
                    args=(session,addr,0,2048,flags)
                    x=take(page(*args))
                    assert x
                    cpu,wall=process_time_ns(),perf_counter_ns()
                    for _ in range(256):
                        y=take(page(*args))
                        assert y==x
                    hot[flags]=[process_time_ns()-cpu,perf_counter_ns()-wall,dig(x)]
                result[name]['hot']=hot
        finally:destroy(session)
    print(json.dumps(result))
else:
    data,out,rounds=Path(sys.argv[1]).resolve(),Path(sys.argv[2]).resolve(),int(sys.argv[3])
    os.environ['NEVERD_THREADS']='1'
    os.environ['PYTHONDONTWRITEBYTECODE']='1'
    if linux:os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    base='base';entry='entry'
    labels=[base,entry,entry+'-copy',base+'-copy']
    def run(stage,names):
        tag=stage.split('-')[0]
        lib=data/(tag+('.so' if linux else '.dylib'))
        cmd=[sys.executable,'-B',__file__,'run',tag,lib,data,','.join(names)]
        cmd[-2]=data/'inputs'
        args=['setarch',platform.machine(),'-R',*cmd]if linux else cmd
        return json.loads(sp.check_output(args,text=True))
    image={k:hashlib.sha256((data/(k+('.so' if linux else '.dylib'))).read_bytes()).hexdigest()for k in (base,entry)}
    all_names=list(json.loads((data/'inputs/samples.json').read_bytes()))
    watch=['avcodec-pe32','openblas-i386-core2','openblas-i386-nehalem','arm64-ls']
    rng=random.Random(58139)
    experiments={'isolated':[[k]for k in watch], 'no-putty':[[k for k in all_names if k!='putty-pe32']], 'reversed':[list(reversed(all_names))], 'after-putty':[['putty-pe32']+watch]}
    if linux:
        # No allocator change to the product. Hold glibc's release policy
        # fixed in a control to distinguish the initial heap left by PuTTY.
        experiments['fixed-glibc']=experiments['after-putty']
    opts=os.getenv('EXPERIMENTS')
    if opts:experiments={k:experiments[k]for k in opts.split(',')}
    canonical={}
    for name,cases in experiments.items():
        if name=='fixed-glibc':
            os.environ['MALLOC_MMAP_THRESHOLD_']='131072'
            os.environ['MALLOC_TRIM_THRESHOLD_']='131072'
        records=[]
        for j in range(rounds if name in ('isolated','no-putty')else max(rounds//2,6)):
            if j%2==0:rng.shuffle(labels)
            else:labels.reverse()
            block={}
            for stage in labels:
                block[stage]={}
                for case in cases:
                    v=run(stage,case)
                    for k,x in v.items():
                        assert canonical.setdefault(k,x['digest'])==x['digest']
                    block[stage].update(v)
            records.append(block)
            (out/('control-'+name+'.json')).write_text(json.dumps(dict(samples=canonical,cases=cases,images=image,blocks=records))+'\n')
            print(name,j+1,flush=True)
