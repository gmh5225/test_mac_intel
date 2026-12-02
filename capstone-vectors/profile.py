import hashlib,io,json,math,os,platform,statistics,subprocess as sp
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from traffic_symbols import read

def collect(r,w,src,build,lib,iced,flags,save,m,cases):
    get=lambda *args:sp.check_output(args,text=True).strip()
    rd=lambda f:json.loads(f.read_bytes())
    host=platform.machine();original=rd(r/'base-images.json')[host];fixtures=rd(r/'fixture-reference.json')
    sha=lambda data:hashlib.sha256(data).hexdigest()
    assert sha(lib.read_bytes())==original['archive'] and sha((w/'runner').read_bytes())==original['score_program']
    exe=w/'foreign-base';get('clang++','-O3','-std=c++17','-I',src/'include',r/'split-timing.cpp',lib,*flags,'-o',exe)
    preload=w/'epoch.so';get('clang','-std=c11','-O2','-shared','-fPIC',r/'epoch.c','-ldl','-o',preload)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});fixed=['setarch',host,'-R']
    measures={};image=sha(exe.read_bytes());path=w/'event.out'
    for s in rd(r/'training.json'):
        arch=s['arch'];mode='aarch64'if arch=='arm64'else arch
        deb=w/(arch+'.deb');get('curl','-fsSL','--retry','3','--max-time','120',s['url'],'-o',deb)
        assert sha(deb.read_bytes())==s['package_sha256']
        binary=deb_binary(deb,'ls');deb.unlink();sec=ELFFile(io.BytesIO(binary)).get_section_by_name('.text')
        raw=sec.data();text=w/(arch+'.text');text.write_bytes(raw);address=sec['sh_addr']
        identity=dict(binary=sha(binary),text=sha(raw),address=address,bytes=len(raw),package=s['package_sha256'])
        assert identity==fixtures[arch]
        for out in range(3):
            arg=lambda n:[exe,mode,text,str(out),str(n),str(address)]
            one=list(map(int,get(*fixed,*arg(1)).split()));reps=max(1,math.ceil(10e6/max(one[0],1)))
            native=[list(map(int,get(*fixed,*arg(reps)).split()))for _ in range(7)]
            assert all(v[2:]==native[0][2:]for v in native)
            runs=[]
            for n in (1,2):
                truth=list(map(int,get(*fixed,*arg(n)).split()))[2:]
                assert truth[:2]==[n*v for v in one[2:4]]
                call=['valgrind','--tool=callgrind','--instr-atstart=no','--cache-sim=yes','--branch-sim=yes','--compress-strings=no','--callgrind-out-file='+str(path),*arg(n)]
                z=sp.run(call,env=dict(os.environ,LD_PRELOAD=str(preload)),capture_output=True,text=True,timeout=300)
                if z.returncode or z.stderr.count('decoder-profile-edges=2')!=1:raise RuntimeError(z.stderr[-2300:])
                assert list(map(int,z.stdout.split()))[2:]==truth
                dump=w/'event.out.1';parsed=read(dump,None,None)
                assert all(parsed['events'].get(k,0)==v for k,v in parsed['accounted'].items())
                runs.append(parsed);dump.unlink();path.unlink()
            a,b=runs;fields=('Ir','Dr','Dw')
            def subtract(left,right):return [right.get(k,0)-left.get(k,0)for k in fields]
            funcs={fn:subtract(a['exclusive'].get(fn,{}),b['exclusive'].get(fn,{}))for fn in a['exclusive'].keys()|b['exclusive'].keys()}
            totals=subtract(a['events'],b['events'])
            assert [sum(v[i]for v in funcs.values()) for i in range(3)]==totals
            measures[arch+'/'+str(out)]=dict(oracle=one[2:],records=one[2],cpu_ns=statistics.median(v[0]for v in native)/reps,wall_ns=statistics.median(v[1]for v in native)/reps,totals=totals,functions=funcs)
            save('rows',measures)
        text.unlink()
    save('complete',dict(complete=True,host=host,cases=len(measures),fixture=fixtures,source=rd(r/'tree.json')['commit'],archive=original['archive'],executable=image))

