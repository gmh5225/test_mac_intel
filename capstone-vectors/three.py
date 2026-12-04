from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from writer_layout import capture

def group(r,w,base,build,lib,ice,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    src=rd(r/'source.json');signed=rd(r/'verified-layout.json')
    assert platform.machine()=='x86_64'
    images={};layouts={};stages=('base','compact','page','code','reuse')
    def link(stage,extra=()):
        exe=w/('score-'+stage)
        run('clang++',w/'driver.o',lib,ice,*extra,*flags,'-o',exe)
        shutil.copy2(exe,w/(exe.name+'-copy'))
        return capture(exe)
    def section(stage,key):return layouts[stage]['sections'][key]
    for stage in ('base','compact','reuse'):
        if stage!='base':
            run('git','-C',base,'read-tree','--reset','-u',src['base']['tree'])
            patch=r/(stage+'.patch');assert sha(patch)==src[stage]['sha256']
            run('git','-C',base,'apply','--index',patch);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[stage]['tree']
        objects={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if stage=='base':original=objects
        diff=sorted(n for n,digest in objects.items() if original[n]!=digest)
        assert objects.keys()==original.keys() and diff==([] if stage=='base' else ['X86Sse64Output.c.o'])
        layouts[stage]=link(stage)
        images[stage]=dict(archive=sha(lib),file=layouts[stage]['file'],changed=diff,tree=src[stage]['tree'])
        if stage in ('base','compact'):assert layouts[stage]['file']==signed[stage]
        if stage!='compact':continue
        formatter='.cs_x86_amd64_text';last='.cs_arm_offset_number';scan='.cs_x86_batch64_text'
        delta=section('base',formatter)[1]-section(stage,formatter)[1];assert delta==128
        for ctrl,where in [('page',last),('code',formatter)]:
            # Link the very same library, with only unreachable bytes appended after the named function section.
            asm=w/(ctrl+'.s');obj=w/(ctrl+'.o')
            asm.write_text('.section '+where+',"ax",@progbits\n.zero '+str(delta)+'\n.section .note.GNU-stack,"",@progbits\n')
            run('clang','-c',asm,'-o',obj);layouts[ctrl]=link(ctrl,[obj])
            images[ctrl]=dict(archive=sha(lib),file=layouts[ctrl]['file'],section=where,padding=delta,tree=src[stage]['tree'])
        for name,l in layouts.items():save('layout-check-'+name,l)
        assert section('compact',scan)[0]+delta==section('base',scan)[0]
        assert section('page',scan)[0]==section('compact',scan)[0] and section('code',scan)[0]==section('base',scan)[0]
        assert section('page','.rodata')[0]==section('code','.rodata')[0]==section('base','.rodata')[0]
        assert section('compact','.rodata')[0]+4096==section('base','.rodata')[0]
        assert section('page','.cs_x86_native_batch_rodata')==section('code','.cs_x86_native_batch_rodata')
    save('images',images);save('layout-check-reuse',layouts['reuse'])
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    fixed=FixedProgram(w,'score',save);timings={}
    for name in ('libmvec-amd64','putty-complete','libssl3t64-i386','jpeg-avx2-i386','openssl-ifma'):
        for mode in (0,1,2):
            _,data,ix,bits=cases[name+'/'+str(mode)];peer='iced' if mode==0 else 'fast'
            labels=[(s,c,'private') for s in stages for c in ('','-copy')]+[('base',c,peer) for c in ('','-copy')]
            def visit(label,reps):
                s,c,eng=label;exe=fixed.select(s+c)
                return list(map(int,get('setarch','x86_64','-R',exe,eng,str(mode),str(reps),data,ix,bits).split()))
            first=[visit(t,1) for t in labels];reps=1
            while min(min(z[:2]) for z in first)<25000:
                reps*=4;first=[visit(t,reps) for t in labels]
            assert len({tuple(z[2:5]) for z in first})==1
            n=max(1,math.ceil(8e6*reps/min(z[0] for z in first)));want={t:visit(t,n)[2:] for t in labels}
            assert len({tuple(v) for t,v in want.items() if t[2]=='private'})==1
            key=name+'/'+str(mode);rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']);blocks=[]
            for _ in range(23):
                rng.shuffle(labels);block={}
                for t in labels+labels[::-1]:
                    z=visit(t,n);assert z[2:]==want[t] and min(z[:2])>0
                    s,c,eng=t;k=(s if eng=='private' else eng)+c
                    v=block.setdefault(k,[0,0]);v[0]+=z[0];v[1]+=z[1]
                blocks.append(block)
            timings[key]=dict(blocks=blocks,reps=n,expected=want['base','','private']);save('timings',timings)
    save('complete',dict(complete=True,source=src,images=images,cases=len(timings),iced=m['iced_revision']))

