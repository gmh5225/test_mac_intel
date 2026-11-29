"""Keep Callgrind instrumentation in a separately linked benchmark driver."""
from pathlib import Path
import collections,hashlib,json,platform,re,subprocess as sp
from counter import profile
def visit(r,w,src,lib,ice,flags,stage,cases,save):
    raw=(w/'driver.cpp').read_text();point='Result timed=run(reps);';assert raw.count(point)==1
    if stage=='base':
        (w/'epoch.cpp').write_text('#include <valgrind/callgrind.h>\n'+raw.replace(point,'CALLGRIND_START_INSTRUMENTATION; CALLGRIND_ZERO_STATS; Result timed=run(reps); CALLGRIND_DUMP_STATS_AT("measure"); CALLGRIND_STOP_INSTRUMENTATION;'))
        sp.run(['clang++','-O3','-DNDEBUG','-std=c++17','-I',src,'-I',src/'include','-c',w/'epoch.cpp','-o',w/'epoch.o'],check=True)
    binary=w/'epoch-runner';sp.run(['clang++',w/'epoch.o',lib,ice,*flags,'-o',binary],check=True)
    target=json.loads((r/'windows.json').read_bytes())[platform.machine()];out={}
    for k,row in target.items():
        name,mode,kind=k.split('/');_,data,_,bits=cases[name+'/'+mode];index=w/'window.tsv'
        index.write_text(''.join('%d %d %d\n'%tuple(v)for v in row['windows']))
        assert hashlib.sha256(index.read_bytes()).hexdigest()==row['span_sha']
        args=[binary,'capstone',mode,'1',data,index,bits]
        ordinary=list(map(int,sp.check_output(args).split()))[2:]
        assert ordinary[:3]==row['checks']
        dump=w/'evex-epoch';got=list(map(int,sp.check_output(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=no','--dump-line=yes','--compress-pos=no','--compress-strings=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(dump),'--log-file='+str(w/'vg-epoch.log'),*args]).split()))
        assert got[2:]==ordinary and ordinary[0]==row['records'];reports=list(w.glob('evex-epoch*'))
        f,=[v for v in reports if 'Client Request: measure' in v.read_text(errors='replace')];epoch=profile(f);ir=epoch['events'].index('Ir');symbols=collections.Counter()
        for sym,values in epoch['exclusive'].items():symbols[re.sub(r"'\d+$",'',sym)]+=values[ir]
        out[k]=dict(ordinary_check=ordinary,records=ordinary[0],span=row['span_sha'],counts=dict(zip(epoch['events'],epoch['totals'])),exclusive_ir=dict(symbols))
        for f in reports:f.unlink()
    save('regions-'+stage,out)

