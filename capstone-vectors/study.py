import hashlib,math,os,random,runpy,shutil,subprocess as sp
from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from project_att import generate
def measure(r,w,base,build,lib,ice,flags,cases,manifest,save):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*argv):sp.run(argv,check=True)
    def get(*argv):return sp.check_output(argv,text=True)
    driver=(r/'driver.cpp').read_text()
    line='  cs_insn *insn=cs_malloc(handle);'
    assert driver.count(line)==1
    (w/'att.cpp').write_text(driver.replace(line,'  if(cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT)!=CS_ERR_OK) return 4;\n'+line))
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',w/'att.cpp','-o',w/'att.o')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'all-records.cpp','-ldl','-o',w/'all-records')
    stages=('base','words','dictionary','direct')
    g,p=[runpy.run_path(str(base/'suite/synctools'/(n+'.py'))) for n in ('x86_mnemonic_sizes','x86_printer_dispatch')]
    src=base/'arch/X86/X86GenAsmWriter.inc';original=src.read_text()
    baseline={};inputs={n.rsplit('/',1)[0]:(f,rg,b) for n,(_,f,rg,b)in cases.items()}
    evidence={};fields={};timings={}
    spec=__import__('json').loads((r/'projected.json').read_bytes())[manifest['checkout_commit']]
    for stage in stages:
        packed=None;meta=None
        if stage!='base':
            rendered,packed,meta=generate(original,g,p,stage);assert meta==spec[stage]
            src.write_text(rendered);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        objects={str(f.relative_to(build)):sha(f)for f in build.rglob('*.c.o')}
        if stage=='base':baseline=objects
        assert sorted(Path(k).name for k in baseline if objects[k]!=baseline[k])==([] if stage=='base'else ['X86ATTInstPrinter.c.o'])
        obj=next(build.rglob('X86ATTInstPrinter.c.o'))
        with obj.open('rb')as stream:
            elf=ELFFile(stream)
            code_bytes=sum(s['sh_size']for s in elf.iter_sections() if s['sh_flags']&4)
            rodata_bytes=sum(s['sh_size']for s in elf.iter_sections() if s.name.startswith('.rodata'))
        exe=w/('plans-'+stage)
        run('clang++',w/'att.o',lib,ice,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        so=w/(stage+'.so')
        run('clang','-shared','-fPIC','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
        pos=None
        if packed is not None:
            with exe.open('rb')as stream:
                sec=ELFFile(stream).get_section_by_name('.rodata');b=sec.data()
                off=b.index(packed);assert b.find(packed,off+1)==-1
                pos=off+sec['sh_addr']
        evidence[stage]=dict(archive=sha(lib),exe=sha(exe),printer_object=sha(obj),object_count=len(objects),code_bytes=code_bytes,rodata_bytes=rodata_bytes,table_address=pos,meta=meta)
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
    src.write_text(original)
    assert not get('git','-C',base,'diff','--name-only').strip()
    program=FixedProgram(w,'plans',save)
    tags=[x+s for x in stages for s in ('','-copy')]
    for name,(f,rg,bits)in inputs.items():
        for route in ('private','capstone'):
            for mode in (1,2):
                key=route+'/'+name+'/'+str(mode)
                def take(tag,n):
                    return list(map(int,get('setarch',os.uname().machine,'-R',program.select(tag),route,str(mode),str(n),f,rg,str(bits)).split()))
                first=take('base',1);reps=max(1,math.ceil(10_000_000/first[0]))
                expected=take('base',reps)[2:];rng=random.Random('att-operand-sequence/'+key);cycles=[]
                for _ in range(17):
                    order=tags.copy();rng.shuffle(order);block={}
                    for tag in order+order[::-1]:
                        vals=take(tag,reps);assert len(vals)==6 and vals[2:]==expected and min(vals[:2])>0
                        pair=block.setdefault(tag,[0,0]);pair[0]+=vals[0];pair[1]+=vals[1]
                    cycles.append(block)
                timings[key]=dict(repeats=reps,checks=expected,cycles=cycles);save('timings',timings)
    assert len(timings)==24
    return dict(stages=stages,records=3*sum(v[0]for v in fields.values()),cells=len(timings))

