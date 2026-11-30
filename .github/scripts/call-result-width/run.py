"""Run the full generated source with the owning test's corrected object and both sanitizers."""
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,os,platform,shutil,subprocess as sp,sys
d=Path(__file__).resolve().parent
project,out=map(lambda s:Path(s).resolve(),sys.argv[1:3])
cc=shutil.which(sys.argv[3] if len(sys.argv)>3 else "clang")
assert cc
def call(args,**kw):
    r=sp.run(list(map(str,args)),capture_output=True,timeout=90,**kw)
    if r.returncode:
        raise RuntimeError((r.args,r.returncode,r.stdout.decode(errors="replace"),r.stderr.decode(errors="replace")))
    return r.stdout
def sha(s):return hashlib.sha256(s).hexdigest()
expected=json.loads((d/"expected.json").read_bytes())
head=call(["git","-C",project,"rev-parse","HEAD"]).decode().strip()
text=(project/expected["file"]).read_text().split("TEST("+expected["test"].replace(".",", ")+") {",1)[1].split("\nTEST(",1)[0]
main=text.split('compileAndRun(Source + R"(\n',1)[1].split('\n)");',1)[0]+"\n"
generated=(d/"generated.c").read_bytes()
assert sha(generated)==expected["generated"] and sha(main.encode())==expected["main"]
# Make a second main that checks the real double and integer paths on independent values.
more=r"""
int main(void) {
  for (int i = -1024; i <= 1024; ++i) {
    int64_t n = (int64_t)i * 1048576 + 3;
    int64_t before = n;
    double sum = (double)i * 0.5 + 0.25;
    double step = (double)(i % 17) * 0.125;
    double want = sum + step;
    either((intptr_t)&sum, (intptr_t)&n, 1, step);
    if (sum != want || n != before) return 1;
    either((intptr_t)&sum, (intptr_t)&n, 0, step);
    if (sum != want || n != before * 2) return 2;
  }
  return 0;
}
"""
args=["-std=c11","-fsanitize=undefined,address","-fno-sanitize-recover=undefined","-Werror=uninitialized","-Werror=return-type"]
if sys.platform=="darwin":
    args.extend(["-arch","x86_64","-isysroot",call(["xcrun","--show-sdk-path"]).decode().strip()])
if os.name=="nt":args.append("-shared-libasan")
rows={}
macros=call([cc,"-dM","-E","-x","c","-"],input=b"").decode().splitlines()
widths={n:int(next(v.split()[-1] for v in macros if v.startswith("#define "+n+" "))) for n in ("__SIZEOF_LONG__","__SIZEOF_LONG_LONG__","__SIZEOF_POINTER__")}
assert widths["__SIZEOF_LONG_LONG__"]==widths["__SIZEOF_POINTER__"]==8 and widths["__SIZEOF_LONG__"]==(4 if os.name=="nt" else 8)
with TemporaryDirectory() as tmp:
    root=Path(tmp)
    if os.name=="nt":
        name="clang_rt.asan_dynamic-x86_64.dll"
        dll=Path(call([cc,"-print-file-name=lib/windows/"+name]).decode().strip())
        assert dll.is_file()
        shutil.copyfile(dll,root/name)
    for name,body,want in (("original",main,0),("all",more,0),("control",more.replace("before * 2","before * 3"),2)):
        src=root/"program.c";src.write_bytes(generated+body.encode())
        values={}
        for opt in ("-O0","-O2"):
            exe=root/("sample.exe" if os.name=="nt" else "sample")
            call([cc,*args,opt,src,"-o",exe],cwd=root)
            a=sp.run([exe],cwd=root,capture_output=True,timeout=35)
            assert (a.returncode,a.stdout,a.stderr)==(want,b"",b""),(name,opt,a.returncode,a.stderr)
            values[opt]=a.returncode
        rows[name]=values
out.mkdir(parents=True,exist_ok=True)
(out/"call-result.json").write_text(json.dumps(dict(head=head,host=platform.platform(),compiler=call([cc,"--version"]).decode().splitlines()[0],widths=widths,
    checked=2049,branches=2,observations=rows,generated=expected["generated"],main=expected["main"]),indent=2)+"\n")
print("Both original branches and 2,049 additional pairs passed ASan+UBSan at O0 and O2.")
