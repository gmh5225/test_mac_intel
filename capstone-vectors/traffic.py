"""Count and attribute data references in the timed region of the exact Release ELF."""
from pathlib import Path
import gzip, hashlib, json, os, platform, shutil, subprocess as sp

def collect(r,w,src,build,lib,iced,flags,save,manifest,cases):
    from traffic_symbols import read
    host=platform.machine();runner=w/'runner';e=r.parent/'evidence'
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    base=json.loads((r/'base-images.json').read_bytes())[host]
    assert sha(lib)==base['archive'] and sha(runner)==base['score_program']
    so=w/'epoch.so';sp.run(['clang','-std=c11','-O2','-fPIC','-shared',r/'epoch.c','-ldl','-o',so],check=True)
    profile=w/'traversal.profile';rows={}
    for sample in ('openssl-ifma','jpeg-avx2-i386'):
        for mode in (0,1,2):
            _,f,idx,bits=cases[sample+'/'+str(mode)]
            for engine in ('capstone','private',('fast' if mode else 'iced')):
                key='/'.join((sample,str(mode),engine));trials=[]
                for n in (1,2):
                    args=[runner,engine,str(mode),str(n),f,idx,bits]
                    raw=list(map(int,sp.check_output(args,text=True).split()))[2:]
                    cmd=['valgrind','--tool=callgrind','--instr-atstart=no','--cache-sim=yes','--branch-sim=yes',
                         '--compress-strings=no','--callgrind-out-file='+str(profile),*args]
                    z=sp.run(cmd,env=dict(os.environ,LD_PRELOAD=str(so)),text=True,capture_output=True,timeout=90)
                    if z.returncode or z.stderr.count('decoder-profile-edges=2')!=1:raise RuntimeError(z.stderr[-2500:])
                    assert list(map(int,z.stdout.split()))[2:]==raw
                    dump=profile.with_suffix('.profile.1')
                    p=read(dump,None,None);assert p['events']['Ir']>raw[0] and p['events']['Dw']>raw[0] and p['events']['Dr']>raw[0]
                    assert all(v==p['events'][k] for k,v in p['accounted'].items() if k in ('Ir','Dw','Dr')),(p['accounted'],p['events'])
                    if n==1:
                        packed=e/(key.replace('/','-')+'.callgrind.gz')
                        with dump.open('rb') as inp, gzip.open(packed,'wb',compresslevel=6)as out:shutil.copyfileobj(inp,out)
                        with gzip.open(packed,'rb') as stream:assert hashlib.sha256(stream.read()).hexdigest()==sha(dump)
                        p['raw_profile']=dict(file=packed.name,raw_sha256=sha(dump),gzip_sha256=sha(packed))
                    else:
                        assert raw[0]==2*trials[0]['checks'][0] and raw[1]==2*trials[0]['checks'][1]
                    trials.append(dict(checks=raw,events=p['events'],exclusive=p['exclusive'],raw_profile=p.get('raw_profile')))
                    dump.unlink();profile.unlink()
                rows[key]=trials;save('traffic',rows)
    assert len(rows)==18
    save('complete',dict(complete=True,rows=len(rows),host=host,source=manifest,runner=sha(runner),archive=sha(lib),iced_archive=sha(iced),profiler=sp.check_output(['valgrind','--version'],text=True).strip()))

