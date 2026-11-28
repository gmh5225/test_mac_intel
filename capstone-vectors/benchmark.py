from pathlib import Path
from collections import defaultdict
import math
import os
import random
import shutil
import subprocess as sp

def measure(w, cases, foreign, save):
    tags = ('base','decode','print','both')
    checks, timings = {}, {}
    for name in ('public','fixed'):
        src = Path(__file__).resolve().parent / ('records-'+name+'.cpp')
        sp.run(['clang++','-O2','-std=c++17','-I',src.parent.parent/'source/include',src,'-ldl','-o',w/('records-'+name)],check=True)
    def row(name,family,args,is_x86):
        programs={tag:(w/(family+'-'+tag),args) for tag in tags}
        programs['copy']=programs['base']
        # Measure both formatters in their original build too.
        if is_x86:
            programs['fast']=(programs['base'][0],['fast',*args[1:]])
        def take(t,n):
            exe, argv = programs[t]
            call=list(argv)
            call[2 if is_x86 else 3]=str(n)
            return list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',exe,*call]).split()))
        warm = {t:take(t,1) for t in programs}
        assert all(v[2:5]==warm['base'][2:5] for v in warm.values())
        n = max(1, math.ceil(9e6/min(v[0] for v in warm.values())))
        oracle = {t:take(t,n)[2:] for t in programs}
        assert all(v==oracle['base'] for t,v in oracle.items() if t!='fast')
        assert all(v[:3]==oracle['base'][:3] for v in oracle.values())
        rng=random.Random('heldout-decoder-printer/'+name)
        order=list(programs);blocks=[]
        for _ in range(17):
            rng.shuffle(order)
            block=defaultdict(lambda:[0,0])
            for tag in order+order[::-1]:
                v=take(tag,n)
                assert v[2:]==oracle[tag]
                block[tag][0]+=v[0]
                block[tag][1]+=v[1]
            blocks.append(dict(block))
        timings[name]=dict(reps=n,checks=oracle,blocks=blocks)
        save('timings',timings)
    for k,(m,blob,ext,bits) in cases.items():
        if m==0:
            name=k.split('/')[0]
            checks[name]={}
            for tag in tags[1:]:
                for route in ('public','fixed'):
                    lines=[list(map(int,z.split())) for z in sp.check_output([w/('records-'+route),w/'base.so',w/(tag+'.so'),blob,ext,bits],text=True).splitlines()]
                    assert len(lines)==4 and all(x==lines[0] for x in lines)
                    checks[name][tag+'/'+route]=lines[0]
            save('identical-records',checks)
        for route in ('private','capstone'):
            row(route+'/'+k,'x86',[route,str(m),'1',blob,ext,bits],True)
    for item in foreign:
        for mode in range(3):
            name='foreign/'+item['name']+'/'+str(mode)
            row(name,'foreign',[item['arch'],w/(item['name']+'.text'),str(mode),'1'],False)
    assert len(timings)==51 and len(checks)==6

