"""Compare matching decoder and formatter images with a common executable inode and two independent labels."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    get=lambda *a:sp.check_output(a,text=True).strip()
    stages=('base','control','pairs')
    objects={};images={};previous=m['base_commit'];reports={}
    from elftools.elf.elffile import ELFFile
    sections={}
    for stage in stages:
        if stage!='base':
            descriptor=json.loads((r/('control.json'if stage=='control'else'pair.json')).read_bytes())
            patch=r/('control.patch'if stage=='control'else'enable.patch')
            assert sha(patch)==descriptor.get('increment_sha256',descriptor['sha256']) and descriptor.get('patch_base',descriptor['parent'])==previous
            get('git','-C',base,'apply','--index',patch)
            assert get('git','-C',base,'write-tree')==descriptor['tree']
            previous=descriptor['commit'];sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
            sp.run(['clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/('score-'+stage)],check=True)
        else:shutil.copyfile(w/'runner',w/'score-base')
        obj,=build.rglob('X86VexRegisterImmediate.c.o')
        with obj.open('rb')as stream:
            elf=ELFFile(stream);sections[stage]={z.name:[z['sh_size'],hashlib.sha256(z.data()).hexdigest()]for z in elf.iter_sections()if z['sh_flags']&2 or z['sh_type'] in ('SHT_RELA','SHT_REL')}
        exe=w/('score-'+stage);exe.chmod(0o755);shutil.copyfile(exe,w/('score-'+stage+'-copy'))
        objects[stage]={str(f.relative_to(build)):sha(f) for f in build.rglob('*.c.o')}
        images[stage]=dict(commit=previous,archive=sha(lib),executable=sha(exe))
        spans={}
        for k,(mode,raw,idx,bits)in cases.items():
            if mode:continue
            audit=get(exe,'audit','0','1',raw,idx,bits);rows=[list(map(int,l.split()))for l in audit.splitlines()]
            assert all(z[3]==z[4] and z[1]==z[5]for z in rows)
            spans[k]=[hashlib.sha256(audit.encode()).hexdigest(),len(rows),sum(z[4]for z in rows)]
        assert not reports or reports['base']==spans;reports[stage]=spans
    diff={a+'/'+b:[Path(k).name for k in objects[a]if objects[a][k]!=objects[b][k]]for a,b in [('base','control'),('control','pairs')]}
    assert len(objects['base'])==60 and diff['control/pairs']==['X86VexRegisterImmediate.c.o'] and sorted(diff['base/control'])==['X86VectorFallback64.c.o','X86VexRegisterImmediate.c.o']
    cc=sections['control'];candidate=sections['pairs']
    assert set(cc)==set(candidate) and all(cc[k]==candidate[k]for k in cc if k!='.cs_x86_vex_immediate_rodata')
    assert cc['.cs_x86_vex_immediate_rodata'][0]==candidate['.cs_x86_vex_immediate_rodata'][0] and cc!=candidate
    save('section-identity',sections)
    save('images',dict(stages=images,objects=objects,deltas=diff,spans=reports))
    target=FixedProgram(w,'score',save);affinity=['setarch',platform.machine(),'-R'];cycles={}
    for case,(mode,f,index,bits)in cases.items():
        engines=('capstone','private','iced','fast')if mode else ('capstone','private','iced')
        tags=[(stage,engine,copy)for stage in stages for engine in engines for copy in ('','-copy')]
        def visit(tag,n):
            stage,engine,copy=tag;exe=target.select(stage+copy)
            return list(map(int,get(*affinity,exe,engine,str(mode),str(n),f,index,bits).split()))
        once={t:visit(t,1) for t in tags}
        assert len({tuple(s[2:5])for s in once.values()})==1
        reps=max(1,math.ceil(5e6/min(v[0]for v in once.values())))
        digests={t:visit(t,reps)[2:]for t in tags}
        assert all(digests[t]==digests[('base',t[1],'')]for t in tags)
        rng=random.Random('three linked subjects '+case);blocks=[]
        for _ in range(17):
            rng.shuffle(tags);block={}
            for t in tags+tags[::-1]:
                sample=visit(t,reps);assert sample[2:]==digests[t] and min(sample[:2])>0
                count=block.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);count[0]+=sample[0];count[1]+=sample[1]
            blocks.append(block)
        cycles[case]=dict(reps=reps,checks={t[0]+'/'+t[1]+t[2]:v for t,v in digests.items()},blocks=blocks);save('timings',cycles)
    save('complete',dict(complete=True,rows=len(cycles),images=images,neverd=m['neverd'],iced=m['iced_revision'],isa=platform.machine(),cpu=get('lscpu')))

