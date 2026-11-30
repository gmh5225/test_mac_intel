import shlex
from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,tempfile
from foreign_program import compare
r=Path(__file__).resolve().parent;root=r.parent;src=root/'source';ev=root/'evidence';ev.mkdir(exist_ok=True)
q=json.loads((r/'source.json').read_bytes())
def save(k,v):
    f=ev/(k+'.json');tmp=f.with_suffix('.tmp');tmp.write_text(json.dumps(v,indent=2)+'\n');tmp.replace(f)
def run(*a):sp.run(a,check=True)
def get(*a):return sp.check_output(a,text=True).strip()
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
assert get('git','-C',src,'rev-parse','HEAD')==q['base']['commit']
cc=os.environ['CC'];assert cc in ('clang','gcc');cxx='clang++'if cc=='clang'else'g++'
w=Path(tempfile.mkdtemp());reports={}
try:
    save('cpu',get('lscpu','-J'))
    flags=['-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-GNinja','-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER='+cc,'-DCMAKE_CXX_COMPILER='+cxx,'-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_RISCV_SUPPORT=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON']
    units=('riscv_scan_options','riscv_mapping_index','riscv_writeback_postprocess','riscv_instruction_groups','riscv_op_count_iter','riscv_sysreg','riscv_reg_access','riscv_insn_name_segv')
    for tag,desc in q.items():
        if tag!='base':
            assert sha(r/(tag+'.patch'))==desc['sha256']
            run('git','-C',src,'apply','--index',r/(tag+'.patch'))
        assert get('git','-C',src,'write-tree')==desc['tree']
        row={}
        for profile in ('mixed','static','shared'):
            b=w/profile;shared=profile=='shared'
            f=[*flags,'-DCAPSTONE_BUILD_SHARED_LIBS='+('ON' if shared else 'OFF'),'-DCAPSTONE_BUILD_CSTEST='+('OFF' if profile=='mixed' else 'ON')]
            if profile=='mixed':f+=['-DCAPSTONE_'+a+'_SUPPORT=ON'for a in ('X86','AARCH64','ARM','MIPS','PPC')]
            run('cmake','-S',src,'-B',b,*f)
            run('cmake','--build',b,'--parallel','4','--target','capstone_static',*(['capstone_shared']if shared else []),*(units if profile=='static'else[]))
            lib,=b.rglob('libcapstone.a')
            names=get('ar','t',lib).splitlines();assert len(names)==len(set(names))
            save('members-'+profile+'-'+tag,names)
            row[profile]=dict(archive=sha(lib),objects={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest()for n in names})
            if tag=='scoped' and profile in ('static','mixed'):
                cmd,=[c for c in json.loads((b/'compile_commands.json').read_bytes())if Path(c['file']).name=='RISCVInstPrinter.c']
                args=shlex.split(cmd['command']);i=args.index('-o')
                writer=(src/'arch/RISCV/RISCVGenAsmWriter.inc').read_text()
                a=writer.index('static const char *\ngetRegisterName(unsigned RegNo');z=writer.index('\n#ifdef PRINT_ALIAS_INSTR',a)
                (w/'published-registers.h').write_text(writer[a:z].replace('getRegisterName(', 'originalRegisterName('))
                run(*args[:i],'-I',src,'-I',w,r/'register-stream.c',lib,'-o',w/'stream')
                states=int(get(w/'stream'));assert states==7547840
                save('register-stream-'+profile,states)
            if profile=='static':
                text=get('ctest','--test-dir',b,'--no-tests=error','--output-on-failure','-R','^unit_('+'|'.join(units)+')$')
                assert '100% tests passed' in text and all('unit_'+u in text for u in units)
            if profile in ('mixed','static'):
                root=w/(profile+'-programs');root.mkdir(exist_ok=True)
                exe=root/('foreign-'+tag);run(cxx,'-O3','-std=c++17','-I',src/'include',r/'split-timing.cpp',lib,'-lm','-ldl','-no-pie','-o',exe);shutil.copyfile(exe,root/('foreign-'+tag+'-copy'))
                row[profile]['binary']=sha(exe)
                args=['-O2','-I',src,'-I',src/'include','-c',r/'trace.c','-o',w/'trace.o']
                run(cc,*args)
                run(cxx,'-O3','-std=c++17','-I',src/'include',r/'split-timing.cpp',w/'trace.o',lib,
                    '-Wl,--wrap=RISCV_reg_name','-Wl,--wrap=RISCV_LLVM_printInstruction','-lm','-ldl','-no-pie','-o',root/('trace-'+tag))
                import elf_scan
                save('layout-'+profile+'-'+tag,elf_scan.symbols(exe))
                if profile=='static':
                    run(cc,'-shared','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'-static.so'))
            if shared:
                library,=b.rglob('libcapstone.so');target=w/(tag+'.so');shutil.copyfile(library,target)
        reports[tag]=row;save('builds',reports)
    key=platform.machine()+'/'+cc;expected=json.loads((r/'expected.json').read_bytes())[key]
    prior=json.loads((r/'prior-objects.json').read_bytes())[key]
    assert reports['base']==expected
    for pf in ('mixed','static','shared'):
        assert reports['ordered'][pf]['objects']==expected[pf]['objects'] and reports['scoped'][pf]['objects']==prior[pf]
        load=lambda tag:json.loads((ev/('members-'+pf+'-'+tag+'.json')).read_bytes())
        before=load('base');after=load('ordered');assert load('scoped')==after
        i=before.index('RISCVInstPrinter.c.o');assert before[i+1]=='RISCVMapping.c.o'
        assert after==before[:i]+before[i:i+2][::-1]+before[i+2:]
    run(cc,'-O2','-I',src/'include',r/'domain.c','-ldl','-o',w/'domain')
    cases=list(map(int,get(w/'domain',w/'base.so',w/'scoped.so').split()));save('domain',cases)
    assert cases[0]==3145728 and cases[1]>100000
    selected=list(map(int,get(w/'domain',w/'base-static.so',w/'scoped-static.so').split()))
    assert selected==cases
    save('static-domain',selected)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for profile in ('mixed','static'):
        compare(r,w/(profile+'-programs'),lambda name,value:save(profile+'-'+name,value))
        root=w/(profile+'-programs');fixtures=json.loads((ev/(profile+'-foreign-fixtures.json')).read_bytes())
        truth=json.loads((ev/(profile+'-foreign-times.json')).read_bytes());visits={}
        for label,inp in fixtures.items():
            for mode in range(3):
                key=label+'/'+str(mode);refs={}
                for tag in ('base','ordered','scoped'):
                    cmd=[root/('trace-'+tag),'riscv64',root/(label+'.text'),str(mode),'1',str(inp['address'])]
                    p=sp.run(cmd,capture_output=True,text=True,check=True)
                    assert list(map(int,p.stdout.split()))[2:]==truth[key]['one'] and p.stderr.split()[0]=='visits'
                    refs[tag]=list(map(int,p.stderr.split()[1:]));assert len(refs[tag])==2
                visits[key]=refs
        save('visits-'+profile,visits)

    save('complete',dict(complete=True,isa=platform.machine(),cc=cc,compiler=get(cc,'--version').splitlines()[0],source=q,platform=platform.system(),units=units,domain=cases))
finally:
    size=sum(p.stat().st_size for p in w.rglob('*') if p.is_file() and not p.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=size,removed=not w.exists()))
