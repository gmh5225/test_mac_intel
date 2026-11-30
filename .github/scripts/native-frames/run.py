"""Run the original complete frame comparisons and require a changed expected value to fail."""
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,os,platform,shutil,subprocess as sp,sys
d=Path(__file__).resolve().parent
out=Path(sys.argv[1]).resolve();out.mkdir(parents=True,exist_ok=True)
win=os.name=="nt"
cc=os.environ["NEVERD_SOURCE_CLANG"] if win else "/opt/homebrew/opt/llvm@22/bin/clang"
def cmd(args,**kw):return sp.check_output(list(map(str,args)),stderr=sp.STDOUT,text=True,**kw).strip()
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
m=json.loads((d/"expected.json").read_bytes());rows={}
with TemporaryDirectory(prefix="neverd-frame-") as q:
    temp=Path(q)
    if win:
        dll=Path(cmd([cc,"-print-file-name=lib/windows/clang_rt.asan_dynamic-x86_64.dll"]))
        assert dll.is_file();shutil.copy2(dll,temp/dll.name)
        driver=temp/"driver.c";driver.write_text("int neverd_frame_test(void);\nint main(void) { return neverd_frame_test(); }\n")
    for label,case in m.items():
        original=d/(label+".c");body=original.read_text()
        assert sha(original)==case["sha256"] and body.count("(uintptr_t)__builtin_frame_address(0)")==1
        control=body.replace("(uintptr_t)__builtin_frame_address(0)","((uintptr_t)__builtin_frame_address(0) + 1)")
        for level in (("-O1",) if label=="aapcs" else ("-O0","-O2")):
            base=[level,"-std=gnu11","-fno-strict-aliasing","-fno-omit-frame-pointer","-Werror=return-type"]
            sanitizers=["-fsanitize=address,undefined","-fno-sanitize-recover=undefined"] if label!="aapcs" else ["-fno-inline"]
            name=label+level;row={}
            for mode,s,want in (("original",body,0),("changed",control,1)):
                f=temp/(name+mode+".c");f.write_text(s)
                exe=temp/(name+mode+(".exe" if win else ""));obj=exe.with_suffix(".obj")
                if win:
                    common=["--target=x86_64-w64-windows-gnu","-fdwarf-exceptions","-ffreestanding","-Dmain=neverd_frame_test"]
                    extra=["-shared-libasan"] if label!="aapcs" else []
                    cmd([cc,*base,*sanitizers,*extra,*common,"-c",f,"-o",obj])
                    cmd([cc,*base,*sanitizers,*extra,"-rtlib=compiler-rt",driver,obj,"-o",exe])
                else:cmd([cc,"-arch","x86_64",*base,*sanitizers,f,"-o",exe])
                run=sp.run([exe],timeout=30,capture_output=True)
                print(name,mode,run.returncode,flush=True)
                assert run.returncode==want,(name,mode,run.returncode,run.stderr.decode(errors="replace"))
                row[mode]=dict(code=want,sha256=sha(exe))
            rows[name]=row
(out/"frames.json").write_text(json.dumps(dict(inputs=m,compiler=cmd([cc,"--version"]),host=platform.platform(),results=rows),indent=2)+"\n")
