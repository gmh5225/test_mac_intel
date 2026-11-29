import hashlib,math,os,random,runpy,shutil,subprocess as sp
from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
import json
def measure(r,w,base,build,lib,ice,flags,cases,manifest,save):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*argv):sp.run(argv,check=True)
    def get(*argv):return sp.check_output(argv,text=True)
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'all-records.cpp','-ldl','-o',w/'all-records')
    stages=('base','packed','mov','test')
    spec=json.loads((r/'plan-sources.json').read_bytes());baseline={};inputs={n.rsplit('/',1)[0]:(f,rg,b)for n,(_,f,rg,b)in cases.items()}
    evidence={};fields={};timings={}
    for stage in stages:
        if stage!='base':
            run('git','-C',base,'restore','--source=HEAD','--worktree','--staged','--','.')
            pat=r/(stage+'-plan.patch');assert sha(pat)==spec[stage]['sha256']
            run('git','-C',base,'apply','--index',pat)
            assert get('git','-C',base,'write-tree').strip()==spec[stage]['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        objects={str(f.relative_to(build)):sha(f)for f in build.rglob('*.c.o')}
        if stage=='base':baseline=objects
        assert set(objects)==set(baseline)
        delta=[k for k in objects if objects[k]!=baseline[k]]
        obj,=build.rglob('X86Sse64Output.c.o')
        with obj.open('rb')as stream:
            elf=ELFFile(stream)
            code_bytes=sum(s['sh_size']for s in elf.iter_sections() if s['sh_flags']&4)
            body={sec.name:hashlib.sha256(sec.data()).hexdigest() for sec in elf.iter_sections() if sec['sh_flags']&4 and sec['sh_size']}
            rodata_bytes=sum(s['sh_size']for s in elf.iter_sections() if s['sh_flags']&2 and not s['sh_flags']&5)
            syms={x.name:[x['st_size'],x['st_value']]for x in elf.get_section_by_name('.symtab').iter_symbols()if x.name.startswith(('x86_simple_plans','x86_amd64_modrm_plans','x86_simple_outputs','x86_shift_rows','x86_push_rows'))}
        exe=w/('plans-'+stage)
        run('clang++',w/'driver.o',lib,ice,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        so=w/(stage+'.so')
        run('clang','-shared','-fPIC','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
        evidence[stage]=dict(archive=sha(lib),exe=sha(exe),printer_object=sha(obj),object_count=len(objects),text_sha256=body,code_bytes=code_bytes,rodata_bytes=rodata_bytes,symbols=syms,delta=delta)
        save('projection-images',evidence)
        if stage!='base':
            for name,(f,rg,bits)in inputs.items():
                for route in range(8):
                    row=list(map(int,get(w/'all-records',w/'base.so',so,f,rg,str(bits),str(route)).split()))
                    key=name+'/'+str(route)
                    assert len(row)==5 and row[0]>0 and row[2]==sum(int(s.split()[1])for s in rg.read_text().splitlines())
                    if key in fields:assert row==fields[key]
                    fields[key]=row
            save('all-records',dict(through=stage,rows=fields))
    assert len(fields)==48 and len({v['exe']for v in evidence.values()})==4
    from count import count
    count(base,build,lib,r,w,inputs,save)
    run('git','-C',base,'restore','--source=HEAD','--worktree','--staged','--','.')
    assert not get('git','-C',base,'diff','--name-only').strip()
    program=FixedProgram(w,'plans',save)
    tags=[x+s for x in stages for s in ('','-copy')]+['fast','fast-copy']
    for name,(f,rg,bits)in inputs.items():
        for route in ('private','capstone'):
            for mode in (0,1,2):
                key=route+'/'+name+'/'+str(mode)
                def take(tag,n):
                    return list(map(int,get('setarch',os.uname().machine,'-R',program.select('base' if tag.startswith('fast') else tag),('iced' if mode==0 else 'fast') if tag.startswith('fast') else route,str(mode),str(n),f,rg,str(bits)).split()))
                first=take('base',1);reps=max(1,math.ceil(10_000_000/first[0]))
                expected={tag:take(tag,reps)[2:]for tag in tags};assert len({tuple(v[:3])for v in expected.values()})==1 and len({tuple(v)for t,v in expected.items()if not t.startswith('fast')})==1
                rng=random.Random('amd64-secondary-writer/'+key);cycles=[]
                for _ in range(17):
                    order=tags.copy();rng.shuffle(order);block={}
                    for tag in order+order[::-1]:
                        vals=take(tag,reps);assert len(vals)==6 and vals[2:]==expected[tag] and min(vals[:2])>0
                        pair=block.setdefault(tag,[0,0]);pair[0]+=vals[0];pair[1]+=vals[1]
                    cycles.append(block)
                timings[key]=dict(repeats=reps,checks=expected,cycles=cycles);save('timings',timings)
    assert len(timings)==36
    return dict(stages=stages,records=3*sum(v[0]for v in fields.values()),cells=len(timings))

