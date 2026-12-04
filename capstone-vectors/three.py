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
    def layout(path):
        with path.open('rb') as f:
            elf=ELFFile(f)
            return {s.name:[s['sh_addr'],len(s.data()),hashlib.sha256(s.data()).hexdigest()] for s in elf.iter_sections() if (s['sh_flags']&4) or s.name=='.rodata' or s.name.endswith('_rodata')}
    original=layout(w/'score-base');mixed=layout(w/'score-mixed');members=get('ar','t',lib).splitlines()
    item='MCInstStorage.c.o';assert item in members and len(members)==len(set(members))
    from writer_layout import capture
    anchor=capture(w/'score-base')['functions']
    def identity(before,after):
        return {k:{'before':before.get(k),'after':after.get(k)} for k in sorted(before.keys()|after.keys()) if before.get(k)!=after.get(k)}
    poses=[('last',None),('first',members[0]),('before-att','X86ATTRegisterOutput.c.o'),('before-alias','AliasMapping.c.o'),('before-reg32','X86RegisterFallback32.c.o')]
    stats={};chosen=None
    hot=[k for k in original if k.startswith('.cs_x86_') and k.endswith('_text')]
    assert len(hot)>=6
    for key,before in poses:
        archive=w/(key+'.a');shutil.copyfile(lib,archive)
        if before is None:run('ar','mD',archive,item)
        else:
            assert before in members
            run('ar','mbD',before,archive,item)
        run('ranlib','-D',archive);order=get('ar','t',archive).splitlines();assert set(order)==set(members)
        assert all(sp.check_output(['ar','p',archive,n])==sp.check_output(['ar','p',lib,n]) for n in members)
        exe=w/('score-order-'+key);run('clang++',w/'driver.o',archive,ice,*flags,'-o',exe);pos=layout(exe);shapes=capture(exe)['functions']
        affected=[k for k in hot if pos[k][:2]!=original[k][:2]];code_diff=[k for k in hot if pos[k]!=original[k]]
        wanted=['X86_getInstruction','cs_disasm_iter','X86_disasmIterText','X86_disasmIter32']
        program_equal={k:shapes.get(k)==anchor.get(k) for k in wanted if k in anchor}
        stats[key]=dict(index=order.index(item),archive=sha(archive),program=sha(exe),moved=affected,hot_bytes=code_diff,functions=program_equal,sections=identity(original,pos))
        if not affected and not code_diff and all(program_equal.values()) and chosen is None:
            chosen=key;shutil.copyfile(exe,w/'score-layout');(w/'score-layout').chmod(0o755)
        archive.unlink();exe.unlink()
    proof=dict(chosen=chosen,original_member=members.index(item),mixed=identity(original,mixed),placements=stats)
    save('archive-placement',proof)
    if chosen is None:
        save('complete',dict(complete=True,source=src,qualified=False,cases=0));return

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
    save('timings',results);save('complete',dict(complete=True,source=src,images=proof,qualified=True,selected=chosen,cases=len(results)))

