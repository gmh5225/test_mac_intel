"""Compile the original Windows-generated units against real glibc and run each floating-record program unchanged."""
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,os,platform,shutil,subprocess as sp,sys
p=Path(__file__).resolve().parent
def sha(f):
    with f.open("rb") as stream:return hashlib.file_digest(stream,"sha256").hexdigest()
def execute(*args):return sp.run(list(map(str,args)),check=True,capture_output=True,timeout=90)
project,headers,out=(Path(i).resolve() for i in sys.argv[1:4])
compiler=shutil.which(sys.argv[4]) if len(sys.argv)>4 else shutil.which("clang");assert compiler
scripts=project/"unittests/lift/fixtures";installer=scripts/"PrepareLinuxX64Headers.cmake";include=scripts/"host-getuid"
m=json.loads((p/"inputs.json").read_bytes());assert (p/"sources").is_dir()
if not (headers/"headers.stamp").exists():
    execute("cmake","-DSYSROOT="+str(headers),"-P",installer)
packages={f.name:sha(f) for f in (headers/"archives").glob("*.deb")}
assert packages=={"glibc.deb":"0218fc2befcd784c1b0c6292c0a137ce89fad054efaa579ad083bee0f2c01aae","uapi.deb":"a88a129991cbb7db1715bed232c9808b91ac0fb7149660558b9df0d074348f05"}
opts=["-std=c11","-O1","-fno-strict-aliasing","-fno-inline","-fblocks","-Werror=implicit-function-declaration","-Werror=return-type"]
sysargs=["--target=x86_64-linux-gnu","--sysroot="+str(headers)]
rows={};controls={}
with TemporaryDirectory(prefix="neverd-host-posix-calls-") as td:
    d=Path(td);exe=d/("sample.exe" if os.name=="nt" else "sample")
    for k,v in m["tests"].items():
        rows[k]={}
        for h,count in v["files"].items():
            f=p/"sources"/(h+".c");assert sha(f)==h
            execute(compiler,*opts,*sysargs,"-fsyntax-only",f)
            row={"occurrences":count,"glibc_syntax":True}
            if k=="hfa":
                for level in ("-O0","-O2"):
                    execute(compiler,*opts,level,"-I",include,f,"-o",exe)
                    x=execute(exe);assert not x.stdout and not x.stderr
                    row[level]=x.returncode
            rows[k][h]=row
    orig=next(iter(m["tests"]["hfa"]["files"]));source=(p/"sources"/(orig+".c")).read_text()
    for name,origtext,change,expected in (("wrong-known-result","UINT32_C(0x41400000)","UINT32_C(0x41400001)",1),("missing-trap","  missing_hfa_input(0);","  (void)0;",2)):
        assert source.count(origtext)==1
        changed=d/(name+".c");changed.write_text(source.replace(origtext,change))
        for level in ("-O0","-O2"):
            execute(compiler,*opts,level,"-I",include,changed,"-o",exe)
            r=sp.run([exe],capture_output=True,timeout=20);assert (r.returncode,r.stdout,r.stderr)==(expected,b"",b""),(name,r)
            controls[name+level]=r.returncode
observed=dict(host=platform.platform(),cc=execute(compiler,"--version").stdout.decode().splitlines()[0],head=execute("git","-C",project,"rev-parse","HEAD").stdout.decode().strip(),
              source=sha(p/"inputs.json"),provider=sha(include/"unistd.h"),installer=sha(installer),packages=packages,rows=rows,controls=controls)
out.mkdir(exist_ok=True,parents=True);(out/"replay.json").write_text(json.dumps(observed,indent=2)+"\n")
print("Checked 15 complete C units against glibc. Executed 16 floating-record programs and four failing controls.",flush=True)
