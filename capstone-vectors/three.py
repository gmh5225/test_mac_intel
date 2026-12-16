"""Use NeverD's unmodified comparison and snapshot clients with source-pinned dependencies."""
from pathlib import Path
import json,hashlib,sys,shutil,os,subprocess as sp

def group(r,w,base,build,lib,ice,flags,save,m,cases):
    def run(*a,**kw):sp.run(a,check=True,**kw)
    def get(*a,**kw):return sp.check_output(a,text=True,**kw).strip()
    def rd(f):return json.loads(f.read_bytes())
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    root=r.parent
    drivers=root/'neverd-config/tools/neverd-bench/decoder-comparison'
    spec=rd(r/'source.json')
    deps=rd(r/'dep-pins.json')
    for name,pin in deps.items():
        assert get('git','-C',root/name,'rev-parse','HEAD')==pin
    save('cpu',rdjson(get('lscpu','--json')))
    core=min(os.sched_getaffinity(0))
    os.sched_setaffinity(0, set(range(os.cpu_count())))
    z=root/'zydis'; zb=w/'zybuild'
    run('cmake','-G','Ninja','-S',z,'-B',zb,'-DCMAKE_C_COMPILER=clang','-DCMAKE_BUILD_TYPE=Release',
        '-DZYDIS_BUILD_SHARED_LIB=OFF','-DZYDIS_BUILD_TOOLS=OFF','-DZYDIS_BUILD_TESTS=OFF','-DZYDIS_BUILD_EXAMPLES=OFF')
    run('cmake','--build',zb,'--parallel','4','--target','Zydis')
    zy,=zb.rglob('libZydis.a');corelib,=zb.rglob('libZycore.a')
    tools=w/'tools';tools.mkdir()
    for name in ['ar','ranlib','nm','strip']:
        path=shutil.which('llvm-'+name) or shutil.which('llvm-'+name+'-18') or shutil.which(name)
        assert path
        (tools/('llvm-'+name)).symlink_to(path)
    os.environ['PATH']=str(tools)+':'+os.environ['PATH']
    kit=w/'xed-kit'
    run(sys.executable,'mfile.py','--compiler=clang','--opt=3','--no-encoder','-j','4','--install-dir='+str(kit),'install',cwd=root/'xed')
    xed,=kit.rglob('libxed.a')
    ad=w/'public-iced'
    ad.mkdir()
    shutil.copyfile(drivers/'iced.rs',ad/'iced.rs')
    shutil.copyfile(r/'Cargo.lock',ad/'Cargo.lock')
    (ad/'Cargo.toml').write_text((r/'Cargo.toml').read_text().replace('ICED_ROOT',str(root/'iced-source')).replace(',"gas"','').replace(',"fast_fmt"',''))
    run('cargo','build','--locked','--release',cwd=ad)
    rust=ad/'target/release/libiced_compare.a'
    from inputs16 import extra
    ext=extra(r,w,save)
    manifest=[]
    def add(k,path,bits):
        manifest.append(dict(name=k,path=str(path),bits=int(bits)))
    for name,(flat,bin,idx) in ext.items():add(name,flat,16)
    for bits in (16,32,64):
        obj=w/('scalar'+str(bits)+'.o')
        run('clang','-O2','-ffreestanding','-fno-vectorize','-fno-slp-vectorize','-m'+str(bits),'-c',r/'scalar.c','-o',obj)
        text=obj.with_suffix('.text')
        run('objcopy','-O','binary','-j','.text',obj,text)
        add('scalar'+str(bits),text,bits)
    for name in ('putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libmvec-amd64'):
        _,f,index,bits=cases[name+'/0'];add(name,f,bits)
    (w/'manifest.json').write_text(json.dumps(manifest))
    programs={};mode='Release'
    import random,math
    from elftools.elf.elffile import ELFFile
    run("clang++","-O3","-DNDEBUG","-std=c++17","-I",base,"-I",base/"include","-DBOUNDED_TEXT_SIZE","-c",r/"intel-driver.cpp","-o",w/"intel.o")
    bins={}; positions={}
    for tag,node in spec.items():
        patch=r/(tag+'.patch')
        assert get('git','-C',base,'write-tree')==node['from_tree'] and sha(patch)==node['sha256']
        if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4')
        helper,=build.rglob('libcapstone_x86_printer_access.a')
        c=w/('compare-'+tag)
        wrap=['-Wl,--wrap='+sym for sym in ('X86_get_op_access','X86_option','X86_postprinter','X86_scanNativeBatch','X86_decodeRegisterFallback32','X86_decodeATT32VectorMiss','X86_getInstructionAfterExtensions','X86_get_insn_id','cs_option')]
        command=['cmake','-S',drivers,'-B',c,'-G','Ninja','-DCMAKE_BUILD_TYPE='+mode,'-DCMAKE_CXX_COMPILER=clang++',
                 '-DCAPSTONE_SOURCE='+str(base),'-DCAPSTONE_LIBRARY='+str(lib),'-DZYDIS_SOURCE='+str(z),'-DZYDIS_LIBRARY='+str(zy),
                 '-DZYCORE_LIBRARY='+str(corelib),'-DXED_KIT='+str(kit),'-DXED_LIBRARY='+str(xed),'-DICED_LIBRARY='+str(rust)]
        run(*command);run('cmake','--build',c,'--parallel','4')
        for tool in ['decoder-compare','decoder-snapshot']:
            obj,=(c/'CMakeFiles'/(tool+'.dir')).glob('*.cpp.o')
            extra=[zy,corelib,xed,rust]if tool=='decoder-compare' else []
            run('clang++','-O3',obj,lib,helper,*wrap,'-Wl,-T,'+str(base/'arch/X86/X86PrinterAccess.ld'),*extra,*flags,'-o',c/tool)
        interpose=[flag for flag in wrap if flag not in ('-Wl,--wrap=X86_getInstructionAfterExtensions','-Wl,--wrap=X86_get_insn_id')]
        interpose+=['-Wl,-T,'+str(base/'arch/X86/X86PrinterAccess.ld'),'-Wl,--wrap=X86_getInstructionAfterExtensions','-Wl,--wrap=X86_get_insn_id']
        run("clang++",w/"intel.o",lib,*flags,helper,*interpose,"-o",c/"intel")
        run("clang","-std=c11","-O2","-DCAPSTONE_HAS_X86","-I",base/"include",base/"tests/unit/x86_simple_output.c",lib,*flags,helper,*interpose,"-o",c/"unit")
        run(c/"unit")
        bins[tag]={"stock":c/"decoder-compare","iter":c/"intel"}
        bins[tag+'-copy']={}
        positions[tag]={}
        for key,exe in bins[tag].items():
            dest=c/(exe.name+"-copy")
            shutil.copyfile(exe,dest);shutil.copymode(exe,dest)
            assert sha(dest)==sha(exe)
            bins[tag+'-copy'][key]=dest
            with exe.open("rb") as data:
                elf=ELFFile(data)
                syms={}
                for s in elf.get_section_by_name(".symtab").iter_symbols():
                    if s.name not in ("X86_disasmIterIntel16","X86_disasmIterText16","X86_disasmIterATT16","legacy16Memory","X86_disasmIterPacked16","X86_disasmIterExtended16","X86_selectLegacy16","x86Legacy16Scan","x86Legacy16Groups","x86Legacy16ModRM","cs_disasm_iter","legacy16_rows","legacy16_plans") or not s["st_size"]:continue
                    sect=elf.get_section(s["st_shndx"]);at=s["st_value"]-sect["sh_addr"]
                    segment=sect.data()[at:at+s["st_size"]]
                    syms[s.name]=[s["st_value"],len(segment),hashlib.sha256(segment).hexdigest()]
                assert len(syms)==13,list(syms)
                sections={s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()]for s in elf.iter_sections() if s['sh_flags']&2}
                positions[tag][key]=dict(sha=sha(exe),syms=syms,sections=sections)
        programs[tag]=dict(exe=sha(c/'decoder-compare'),snapshot=sha(c/'decoder-snapshot'),lib=sha(lib),helper=sha(helper),args=list(map(str,command)),wraps=wrap)
    meta=dict(source=spec,others=deps,programs=programs,compiler=get('clang','--version'),rust=get('rustc','--version'),neverd=m['neverd'],iced=m['iced_revision'],cpu=get('lscpu','--json'),build='Release -O3 no LTO',dirty=False)

    save("programs",meta);save("positions",positions)
    os.sched_setaffinity(0,{core})
    flat,bio,ix=ext["seabios16"]
    total=rdjson((w/"manifest.json").read_text())
    one=w/"one.tsv";one.write_text("0 %d 1048576\n"%flat.stat().st_size)
    cases=[("stock-flat","stock",flat,None,0),("iter-flat","iter",flat,one,0),("iter-split","iter",bio,ix,0)]
    for tag in ("syslinux-mbr","syslinux-gptmbr","scalar16"):
        cases.append((tag,"stock",Path(next(t['path']for t in total if t['name']==tag)),None,0))
    for tag in ("syslinux-mbr","scalar16"):
        flat=Path(next(t["path"]for t in total if t["name"]==tag))
        for mode in (1,2):cases.append((tag+"-"+str(mode),"stock",flat,None,mode))
    active=w/"active-scalar-client"
    out={}
    for name,route,buf,idx,mode in cases:
        def play(key,n):
            tool=bins["base"if key=="iced"else key][route]
            active.unlink(missing_ok=True)
            os.link(tool,active)
            prefix=["setarch","x86_64","-R",active]
            if route=="stock":
                info=json.loads(get(*prefix,"iced"if key=="iced"else "capstone",["scan","format","detail"][mode],"16",str(n),buf))
                v=[info[k] for k in ("cpu_ns","wall_ns","instructions","rejected","boundary_hash","value_hash")]
            else:v=list(map(int,get(*prefix,"capstone",str(mode),str(n),buf,idx,"16").split()))
            assert len(v)==6 and min(v[:2])>0
            return v
        order=list(bins)+(["iced"] if route=="stock" else [])
        warm=1024 if name.startswith('syslinux-') else 2
        trial={k:play(k,warm)for k in order}
        assert len({tuple(x[2:5])for x in trial.values()})==1
        assert len({tuple(trial[k][2:])for k in bins})==1
        if name.endswith(("flat","split")):assert trial["base"][2:4]==[17418,0]
        reps=max(1,math.ceil(16e6*warm/max(1,min(v[0]for v in trial.values()))))
        first={k:play(k,reps)[2:]for k in order}
        assert len({tuple(x[:3])for x in first.values()})==1
        assert len({tuple(first[k])for k in bins})==1
        rng=random.Random(os.environ["GITHUB_RUN_ID"]+os.environ["RUNNER_NAME"]+name)
        blocks=[]
        for _ in range(23):
            rng.shuffle(order)
            block={key:[0,0]for key in order}
            for key in order+order[::-1]:
                row=play(key,reps)
                assert row[2:]==first[key]
                for j in (0,1):block[key][j]+=row[j]
            blocks.append(block)
        out[name]=dict(reps=reps,records=first,blocks=blocks)
        save("timings",out)
    assert len(out)==10
    save("complete",dict(complete=True,source=spec))
def rdjson(s):return json.loads(s)
