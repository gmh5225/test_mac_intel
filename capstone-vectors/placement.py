"""Restore the two shortened text extents at link time, with no changes to the compiled decoder."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
def measure(r,w,lib,ice,flags,images,cases,save):
    sha=lambda data:hashlib.sha256(data).hexdigest()
    def image(path):
        with path.open('rb') as f:
            elf=ELFFile(f)
            return {s.name:dict(address=s['sh_addr'],size=s['sh_size'],digest=sha(s.data()) if s['sh_flags']&4 else None) for s in elf.iter_sections() if s['sh_flags']&2}
    layouts={};timers={}
    for stem,newstem,obj in [('score','width','driver.o'),('att','dialect','att.o')]:
        base=w/(stem+'-base');typed=w/(stem+'-records')
        assert sha(base.read_bytes())==images['base'][stem] and sha(typed.read_bytes())==images['records'][stem]
        a=image(base);b=image(typed)
        diff={k:a[k]['size']-v['size'] for k,v in b.items() if v['size']!=a[k]['size']};assert diff=={'.cs_x86_amd64_text':36,'.cs_x86_vector_fallback64_text':96},diff
        asm=w/(stem+'.s');pad=w/(stem+'-suffix.o')
        asm.write_text(''.join('.section '+k+',"ax",@progbits\n.fill '+str(n)+',1,0x90\n' for k,n in diff.items())+'.section .note.GNU-stack,"",@progbits\n')
        sp.run(['clang','-c',asm,'-o',pad],check=True)
        exe=w/(newstem+'-records')
        sp.run(['clang++',w/obj,lib,ice,pad,*flags,'-o',exe],check=True)
        c=image(exe);assert a.keys()==b.keys()==c.keys()
        assert all((v['address'],v['size'])==(c[k]['address'],c[k]['size']) for k,v in a.items()),[(k,v,c[k]) for k,v in a.items() if v['address']!=c[k]['address'] or v['size']!=c[k]['size']]
        pieces=('.cs_x86_i386_text','.cs_x86_att_register_text','.cs_x86_memory_fallback32_text','.cs_x86_batch32_text')
        assert all(c[k]['digest']==a[k]['digest'] for k in pieces),[(k,a[k],c[k]) for k in pieces]
        layouts[stem]=dict(sizes=diff,unchanged_x86_32_sections={k:c[k] for k in pieces},natural_i386_shift=b[pieces[0]]['address']-a[pieces[0]]['address'],images={'base':sha(base.read_bytes()),'typed':sha(typed.read_bytes()),'restored':sha(exe.read_bytes())},all_allocated_extents_equal=True)
        shutil.copyfile(base,w/(newstem+'-base'));shutil.copyfile(typed,w/(newstem+'-entry'))
        for stage in ('base','entry','records'):
            name=newstem+'-'+stage;shutil.copyfile(w/name,w/(name+'-copy'))
        timers[stem]=FixedProgram(w,newstem,save)
    save('placement',layouts)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});host=platform.machine();scores={}
    for n in ('libmvec-amd64','openssl-ifma','libssl3t64-amd64','putty-32-0.85','libssl3t64-i386','putty-64-0.85'):
        for mode in (0,1,2):
            _,f,ix,bits=cases[n+'/'+str(mode)]
            stems=('score','att') if mode and n in ('putty-32-0.85','libssl3t64-i386') else ('score',)
            for stem in stems:
                key='/'.join((stem,n,str(mode)));fixed=timers[stem]
                def visit(tag,reps):
                    return list(map(int,sp.check_output(['setarch',host,'-R',fixed.select(tag),'private',str(mode),str(reps),f,ix,bits],text=True).split()))
                tags=[tag+s for tag in ('base','entry','records') for s in ('','-copy')]
                first=[visit(tag,1) for tag in tags];assert len(first[0])==6 and all(q[2:]==first[0][2:] for q in first)
                nreps=max(1,math.ceil(8e6/min(q[0] for q in first)));truth=visit('base',nreps)[2:];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key);blocks=[]
                for _ in range(19):
                    rng.shuffle(tags);block={}
                    for tag in tags+tags[::-1]:
                        v=visit(tag,nreps);assert v[2:]==truth and min(v[:2])>0;z=block.setdefault(tag,[0,0]);z[0]+=v[0];z[1]+=v[1]
                    blocks.append(block)
                scores[key]=dict(reps=nreps,output=first[0][2:],blocks=blocks);save('timings',scores)
    assert len(scores)==22

