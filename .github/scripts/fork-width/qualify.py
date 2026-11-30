"""Check the fork's own instruction-selection tests, native integer results and the six MIPS target outputs."""
from elftools.elf.elffile import ELFFile
from pathlib import Path
from tempfile import TemporaryDirectory
from zipfile import ZipFile
import hashlib,json,os,platform,shutil,subprocess as sp,sys
here=Path(__file__).resolve().parent
def sha(b):return hashlib.sha256(b).hexdigest()
def digest(f):
    with f.open("rb") as s:return hashlib.file_digest(s,"sha256").hexdigest()
def run(*args,data=None,cwd=None):
    return sp.run(list(map(str,args)),cwd=cwd,input=data,check=True,capture_output=True,timeout=180).stdout
def read(f):return json.loads(f.read_bytes())
def loads(f):
    h=hashlib.sha256()
    with f.open("rb") as s:
        for seg in ELFFile(s).iter_segments():
            if seg["p_type"]=="PT_LOAD":
                h.update(str((seg["p_vaddr"],seg["p_flags"],seg["p_memsz"])).encode());h.update(seg.data())
    return h.hexdigest()

def mips(bindir,fixture,d,execute):
    spec=read(fixture/"fixture.json");images=read(fixture/"images.json")
    assert digest(fixture/"fixtures.zip")==spec["assets"]
    bindir=Path(bindir);suffix=".exe" if os.name=="nt" else ""
    mc=bindir/("llvm-mc"+suffix);llc=bindir/("llc"+suffix);lld=bindir/("ld.lld"+suffix)
    rows={}
    with ZipFile(fixture/"fixtures.zip") as z:
        for case,files in spec["files"].items():
            if not case.startswith("small-"):continue
            _,abi,order=case.split("-");p=d/case;p.mkdir();little=order=="le"
            cpu="mips32r2" if abi=="o32" else "mips64r2"
            arch="mips" if abi=="o32" else "mips64"
            triple=arch+("el" if little else "")+"-unknown-linux-"+{"o32":"gnu","n32":"gnuabin32","n64":"gnuabi64"}[abi]
            args=["-mcpu="+cpu,"-target-abi="+abi,"-mattr=+noabicalls"]
            for name,h in files.items():
                if name.endswith(".o"):continue
                source=z.read(case+"/"+name);assert sha(source)==h;(p/name).write_bytes(source)
            run(mc,"-filetype=obj","-triple="+triple,*args,"-o","start.o","start.s",cwd=p)
            for r in ("calc","updated"):
                run(llc,"-filetype=obj","-mtriple="+triple,*args,"-relocation-model=static","-o",r+".o","-",data=(p/(r+".ll")).read_bytes(),cwd=p)
            objects={n:digest(p/n) for n in ("start.o","calc.o","updated.o")}
            assert all(h==files[n] for n,h in objects.items()),(case,objects)
            programs={}
            for r in ("original","section","inplace"):
                f=p/(r+".elf")
                run(lld,"-static","-T","section.ld" if r=="section" else "base.ld","-o",f,"start.o","calc.o" if r=="original" else "updated.o",cwd=p)
                im=loads(f);assert im==images[case][r],(case,r,im,images[case][r])
                row=dict(sha256=digest(f),loadable=im)
                if execute:
                    emulator="qemu-"+{"o32":"mips","n32":"mipsn32","n64":"mips64"}[abi]+("el" if little else "")
                    result=sp.run([emulator,f],input=b"G",capture_output=True,timeout=15)
                    assert (result.returncode,result.stdout,result.stderr)==(25 if r=="original" else 37,b"R",b""),(case,r,result)
                    row.update(emulator=emulator,status=result.returncode,stdout=result.stdout.decode())
                programs[r]=row
            rows[case]=dict(triple=triple,objects=objects,programs=programs)
    assert len(rows)==6
    return rows

def native(llc,cc,triple,module,driver,d,opt="-O2"):
    obj=d/("native.obj" if os.name=="nt" else "native.o")
    exe=d/("native.exe" if os.name=="nt" else "native")
    run(llc,opt,"-mtriple="+triple,"-filetype=obj",module,"-o",obj)
    opts=["-arch","x86_64"] if triple.endswith("apple-macosx") else []
    run(cc,*opts,"-O0",driver,obj,"-o",exe)
    r=sp.run([exe],capture_output=True,timeout=20)
    return dict(code=r.returncode,stdout=r.stdout.decode().strip(),stderr=r.stderr.decode().strip(),object=digest(obj),executable=digest(exe))

if __name__=="__main__":
    bit=Path(sys.argv[1]).resolve();fork=Path(sys.argv[2]).resolve();fixture=Path(sys.argv[3]).resolve();out=Path(sys.argv[4]).resolve()
    head=run("git","-C",fork,"rev-parse","HEAD").decode().strip();assert head==os.environ["LLVM_FORK"]
    suffix=".exe" if os.name=="nt" else ""
    tools={n:bit/(n+suffix) for n in ("llc","llvm-mc","ld.lld","FileCheck")}
    version=run(tools["ld.lld"],"--version").decode().strip();assert head in version,version
    assert platform.machine().lower() in ("x86_64","amd64")
    triple="x86_64-pc-windows-msvc" if os.name=="nt" else "x86_64-apple-macosx" if sys.platform=="darwin" else "x86_64-unknown-linux-gnu"
    cc=shutil.which("clang");assert cc
    source=run("git","-C",fork,"cat-file","blob","HEAD:llvm/test/CodeGen/X86/insert.ll")
    assert source.count(b"; RUN:")==2
    blob=read(here/"sources.json")
    for name,h in blob.items():assert digest(here/name)==h
    checks={}
    with TemporaryDirectory(prefix="neverd-fork-native-") as t:
        d=Path(t);original=d/"insert.ll";original.write_bytes(source)
        for name,target in (("X86","i386-unknown-unknown"),("X64","x86_64-unknown-unknown")):
            assembly=run(tools["llc"],"-mtriple="+target,"-o","-","-",data=source)
            run(tools["FileCheck"],original,"--check-prefixes="+name,data=assembly)
            checks[name]=dict(assembly=sha(assembly),target=target)
        actual=native(tools["llc"],cc,triple,here/"after.ll",here/"oracle.c",d)
        assert actual["code"]==0 and actual["stdout"]=="4096 native x86-64 cases passed" and not actual["stderr"],actual
        m=mips(bit,fixture,d,sys.platform.startswith("linux"))
    out.mkdir(parents=True,exist_ok=True)
    (out/"results.json").write_text(json.dumps(dict(head=head,host=platform.platform(),machine=platform.machine(),triple=triple,version=version,compiler=run(cc,"--version").decode().splitlines()[0],tools={n:digest(f) for n,f in tools.items()},test=sha(source),checks=checks,source=blob,native=actual,cases=4096,mips=m),indent=2)+"\n")
    print(triple,actual["stdout"],len(m),"MIPS ABIs/byte orders",flush=True)
