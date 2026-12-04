"""Change only section extent in the control executable, leaving every baseline archive member intact."""
from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
import hashlib, json, math, os, platform, random, shutil, subprocess as sp

def state(f):
    with f.open('rb') as stream:
        e=ELFFile(stream)
        return {s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()] for s in e.iter_sections() if s['sh_flags']&2 and s['sh_type']!='SHT_NOBITS'}
def measure(r,w,ice,flags,images,save,cases):
    refs=json.loads((r/'early-images.json').read_text())
    stages=['base','text','data','both','entry']
    assert all(images[t][k]==refs[t][k] for t in ('base','entry') for k in ('score','att','archive','api'))
    holders={};maps={}
    for stem,obj in [('att','att.o'),('score','driver.o')]:
        parents={tag:state(w/(stem+'-'+tag)) for tag in ('base','entry')}
        b=parents['base'];e=parents['entry']
        restricted={'.cs_x86_amd64_text':'ax','.cs_x86_amd64_rodata':'a'}
        grows={s:e[s][1]-b[s][1] for s in restricted}
        assert list(grows.values())==[1054,4688]
        for tag,parts in [('text',list(restricted)[:1]),('data',list(restricted)[1:]),('both',list(restricted))]:
            f=w/f'{stem}-{tag}.s';o=f.with_suffix('.o')
            f.write_text('\n'.join(f'.section {s},"{restricted[s]}",@progbits\n.zero {grows[s]}' for s in parts)+'\n.section .note.GNU-stack,"",@progbits\n')
            sp.run(['clang','-c',f,'-o',o],check=True)
            sp.run(['clang++',w/obj,w/'unpadded.a',ice,o,*flags,'-o',w/(stem+'-'+tag)],check=True)
            parents[tag]=state(w/(stem+'-'+tag))
            assert all(parents[tag][s][1]==(e[s][1] if s in parts else b[s][1]) for s in grows)
        for tag in stages:shutil.copyfile(w/(stem+'-'+tag),w/(stem+'-'+tag+'-copy'))
        p=parents['both']
        targets=['.cs_x86_i386_text','.cs_x86_att_register_text','.cs_x86_memory_fallback32_text','.cs_x86_register_fallback32_text']
        assert all(p[s][:2]==e[s][:2] for s in targets)
        maps[stem]=dict(maps=parents,matched_target_extents=targets,exact_target_sections=[s for s in targets if p[s]==e[s]],mismatched_extents=[s for s in e if p[s][:2]!=e[s][:2]])
        holders[stem]=FixedProgram(w,stem,save)
    save('placement',maps)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    rows={};labels=[(tag,copy) for tag in stages for copy in ('','-copy')]
    for stem,name,mode in [('att',n,i) for n in ('putty-32-0.85','jpeg-avx2-i386') for i in (1,2)]+[('score',n,i) for n in ('putty-32-0.85','libssl3t64-i386','libmvec-amd64') for i in (1,2)]:
        mode2,f,idx,bits=cases[name+'/'+str(mode)]
        assert mode==mode2
        def visit(t,reps):
            a=holders[stem].select(''.join(t))
            return list(map(int,sp.check_output(['setarch',platform.machine(),'-R',a,'private',str(mode),str(reps),f,idx,bits],text=True).split()))
        reps=1
        initial=visit(labels[0],1)
        while min(initial[:2])<25000:
            reps*=4;initial=visit(labels[0],reps)
        reps=max(1,math.ceil(10e6*reps/initial[0]))
        first={t:visit(t,reps)[2:] for t in labels};assert len({tuple(v) for v in first.values()})==1
        key=f'{stem}/{name}/{mode}';randomizer=random.Random(key);blocks=[]
        for _ in range(19):
            q=labels[:];randomizer.shuffle(q);block={}
            for t in q+q[::-1]:
                obs=visit(t,reps);assert min(obs[:2])>0 and obs[2:]==first[t]
                prev=block.setdefault(''.join(t),[0,0]);prev[0]+=obs[0];prev[1]+=obs[1]
            blocks.append(block)
        rows[key]=dict(reps=reps,record=first[labels[0]],blocks=blocks);save('paired-layout',rows)
    return len(rows)

