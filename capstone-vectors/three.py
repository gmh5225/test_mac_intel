"""Relink identical decoder objects at independently controlled i386 code and read-only table positions."""
from pathlib import Path
from io import BytesIO
import hashlib, json, math, os, platform, random, shutil, subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from writer_layout import capture

def group(r,w,source,build,lib,ice,flags,save,m,cases):
    def run(*args):
        return sp.check_output(args,text=True).strip()
    def digest(data):
        return hashlib.sha256(data).hexdigest()
    def object_sections(data):
        elf=ELFFile(BytesIO(data))
        return {s.name:[s['sh_addralign'],s['sh_size'],digest(s.data())] for s in elf.iter_sections()
                if s.name and (s['sh_flags']&2 or s['sh_type'] in ('SHT_RELA','SHT_REL'))}
    def directory(archive):
        names=run('ar','t',archive).splitlines()
        assert len(names)==len(set(names))
        return {name:digest(sp.check_output(['ar','p',archive,name])) for name in names}

    assert platform.machine()=='aarch64'
    q=json.loads((r/'source.json').read_bytes())
    oracle=json.loads((r/'natural.json').read_bytes())
    sections=('.cs_x86_i386_text','.cs_x86_i386_rodata')
    masks={'natural':(), 'code':(0,), 'tables':(1,), 'joint':(0,1)}
    stages=[stage if kind=='natural' else stage+'-'+kind for stage in ('base','both') for kind in masks]
    target_object='X86Vex32Output.c.o'
    obj=w/target_object
    tool=shutil.which('llvm-objcopy-18') or shutil.which('llvm-objcopy') or shutil.which('objcopy')
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',source,'-I',source/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    original_object=None
    images={}
    for st in ('base','both'):
        if st=='both':
            patch=r/'whole.patch'
            assert digest(patch.read_bytes())==q['both']['sha256']
            run('git','-C',source,'apply','--index',patch)
            assert run('git','-C',source,'write-tree')==q[st]['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert digest(lib.read_bytes())==oracle[st]['archive']
        members=directory(lib)
        data=sp.check_output(['ar','p',lib,target_object])
        if original_object is None:original_object=digest(data)
        assert digest(data)==original_object
        for kind,selected in masks.items():
            tag=st if not selected else st+'-'+kind
            record=images[tag]={}
            archive=lib
            if selected:
                obj.write_bytes(data)
                args=[part for i in selected for part in ('--set-section-alignment',sections[i]+'='+str(oracle['alignment'][i]))]
                run(tool,*args,obj)
                expected=object_sections(data)
                for i in selected:expected[sections[i]][0]=oracle['alignment'][i]
                assert object_sections(obj.read_bytes())==expected
                archive=w/(tag+'.a')
                shutil.copyfile(lib,archive)
                run('ar','rD',archive,obj)
                run('ranlib','-D',archive)
                expect=dict(members);expect[target_object]=digest(obj.read_bytes())
                actual=directory(archive)
                assert list(actual)==list(expect) and actual==expect
            for prog,driver in [('score','driver.o'),('att','att.o')]:
                exe=w/(prog+'-'+tag)
                run('clang++',w/driver,archive,ice,*flags,'-o',exe)
                shutil.copyfile(exe,w/(exe.name+'-copy'))
                layout=capture(exe)
                record[prog]={'sha256':layout['file'],'sections':{s:layout['sections'][s] for s in sections},
                              'i386':layout['functions']['X86_disasmIter32'][0]}
                if not selected:assert all(record[prog][k]==v for k,v in oracle[st][prog].items()),(tag,prog,record[prog],oracle[st][prog])
                assert record[prog]['i386'][0]==sections[0] and record[prog]['i386'][1]==record[prog]['sections'][sections[0]][0]
                for idx in selected:assert layout['sections'][sections[idx]][0]%oracle['alignment'][idx]==0
            save('positions',images)
    for variant,selected in masks.items():
        if not selected:continue
        for prog in ('score','att'):
            a=images['base-'+variant][prog];b=images['both-'+variant][prog]
            for i in selected:assert a['sections'][sections[i]][:2]==b['sections'][sections[i]][:2],(variant,prog,a,b)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    subjects={'score':['private/'+key for key in ('putty-32-0.85/1','putty-32-0.85/2','libssl3t64-i386/1',
                       'jpeg-avx2-i386/1','putty-64-0.85/1','openssl-ifma/1','openssl-ifma/2','libmvec-amd64/1')],
              'att':['private/'+key for key in ('putty-32-0.85/1','putty-32-0.85/2','openssl-ifma/1','openssl-ifma/2')]}
    rows={}
    for prog,work in subjects.items():
        target=FixedProgram(w,prog,save,stages)
        for subject in work:
            api,case=subject.split('/',1)
            mode,blob,idx,bits=cases[case]
            key=prog+'/'+subject
            def visit(label,n):
                command=('setarch',platform.machine(),'-R',target.select(label),api,str(mode),str(n),blob,idx,str(bits))
                v=[int(x) for x in run(*command).split()]
                assert min(v[:2])>0
                return v
            tags=[st+suffix for st in stages for suffix in ('','-copy')]
            once=[visit(tag,1)for tag in tags]
            assert len({tuple(v[2:]) for v in once})==1
            reps=max(1,math.ceil(14e6/min(v[0]for v in once)))
            fields=visit('base',reps)[2:]
            rng=random.Random(key+os.environ['GITHUB_RUN_ID']+platform.node())
            blocks=[]
            for _ in range(25):
                rng.shuffle(tags);block={}
                for label in tags+tags[::-1]:
                    v=visit(label,reps);assert v[2:]==fields
                    times=block.setdefault(label,[0,0]);times[0]+=v[0];times[1]+=v[1]
                blocks.append(block)
            rows[key]=dict(reps=reps,records=fields,blocks=blocks)
            save('timings',rows)
    save('complete',dict(complete=True,source=q,host=platform.machine(),cases=len(rows),object=original_object))

