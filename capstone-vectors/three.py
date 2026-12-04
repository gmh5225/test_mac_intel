from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
import hashlib,json,math,os,platform,random,shutil,subprocess as sp

def group(r,w,base,build,lib,ice,flags,save,manifest,cases):
    def get(*a): return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    src=json.loads((r/'source.json').read_bytes());proof=json.loads((r/'proven.json').read_bytes());isa=platform.machine()
    assert isa=='x86_64'
    def module(tag):
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    for tag in ('base','mixed'):
        if tag=='mixed':
            patch=r/'mixed.patch';assert sha(patch)==src[tag]['sha256'];get('git','-C',base,'apply','--index',patch)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree'] and sha(lib)==proof[tag]['archive']
        exe=w/('score-'+tag);run('clang++',w/'driver.o',lib,ice,*flags,'-o',exe)
        assert sha(exe)==proof[tag]['score'];module(tag)
    symbol='MCInst_InitConstructedOperands'
    control=w/'score-layout';mixed=w/'score-mixed'
    run('clang++',w/'driver.o','-Wl,-u,'+symbol,'-Wl,--wrap='+symbol,'-Wl,--defsym=__wrap_'+symbol+'=MCInst_Init',lib,ice,*flags,'-o',control)
    def sections(exe):
        with exe.open('rb') as f:
            return {s.name:(s['sh_addr'],s.data()) for s in ELFFile(f).iter_sections() if s['sh_flags']&4}
    def sym(exe):
        with exe.open('rb') as f:
            table=ELFFile(f).get_section_by_name('.symtab')
            return {k:tuple(z[x] for x in ('st_value','st_size')) for k in ('cs_decode_full_insn','MCInst_Init','MCInst_InitConstructedOperands') if (z:=table.get_symbol_by_name(k)[0])}
    a,b=sections(control),sections(mixed);loc=sym(mixed)
    equal=sorted(a)==sorted(b) and all((x,len(y))==(b[k][0],len(b[k][1])) for k,(x,y) in a.items())
    if equal:
        updates=[(address+i,x,y) for k,(address,t) in a.items() for i,(x,y) in enumerate(zip(t,b[k][1])) if x!=y]
        equal=bool(updates) and len(updates)<=4 and all(loc['cs_decode_full_insn'][0]<=n<sum(loc['cs_decode_full_insn']) for n,x,y in updates)
    else:updates=[]
    assemblies={k:get('objdump','-d','--disassemble=cs_decode_full_insn',exe) for k,exe in [('layout',control),('mixed',mixed)]}
    import re
    calls={k:[(int(m[1],16),int(m[2],16)) for m in re.finditer(r'^\s*([a-f0-9]+):.*\bcallq?\s+([a-f0-9]+)',s,re.M)] for k,s in assemblies.items()}
    changed=[(n,old,new) for (n,old),(n2,new) in zip(calls['layout'],calls['mixed']) if n==n2 and old!=new]
    exact=equal and len(changed)==1 and changed[0][1:]==(loc['MCInst_Init'][0],loc[symbol][0])
    evidence=dict(matched=exact,section_positions_match=equal,changes=updates[:12],call_targets=changed,functions=loc,layout_sha256=sha(control),published_baseline=proof)
    save('control',evidence);assert exact,evidence
    for stage in ('base','mixed','layout'):shutil.copyfile(w/('score-'+stage),w/('score-'+stage+'-copy'))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,[w/'base.so',w/'mixed.so'],get,json.loads((r/'published-panels.json').read_bytes()),'score-mixed');save('panels',panels)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});save('cpu',json.loads(get('lscpu','-J')))
    fixed=FixedProgram(w,'score',save);results={}
    for name in ('cpython-pe32','lzma-pe32','putty-32-0.85','sqlite-pe32','jpeg-avx2-i386','libmvec-amd64'):
        _,raw,index,bits=cases[name+'/0']
        for mode in (1,2):
            labels=[s+copy for s in ('base','mixed','layout') for copy in ('','-copy')]
            def visit(k,n):
                return list(map(int,get('setarch',isa,'-R',fixed.select(k),'private',str(mode),str(n),raw,index,bits).split()))
            initial={k:visit(k,1) for k in labels}
            assert all(row[2:]==initial['base'][2:] for row in initial.values())
            reps=max(1,math.ceil(8e6/min(v[0] for v in initial.values())));expected=visit('base',reps)[2:];blocks=[]
            for block in range(25):
                plan=labels.copy();random.Random(f'{name}/{mode}/{block}').shuffle(plan);times={}
                for k in plan+plan[::-1]:
                    v=visit(k,reps);assert v[2:]==expected;times.setdefault(k,[]).append(v[:2])
                blocks.append({k:[x+y for x,y in zip(t[0],t[1])] for k,t in times.items()})
            results[name+'/'+str(mode)]=dict(expected=expected,blocks=blocks)
    save('timings',results);save('complete',dict(complete=True,source=src,images=proof,matched=exact,cases=len(results)))

