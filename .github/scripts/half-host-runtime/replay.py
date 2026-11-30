"""Compare both native conversions with exact integer arithmetic on every finite binary16 value."""
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,os,platform,shutil,subprocess as sp,sys
p=Path(__file__).resolve().parent
project,out=(Path(x).resolve() for x in sys.argv[1:3])
cc=shutil.which(sys.argv[3] if len(sys.argv)>3 else "clang")
assert cc
def cmd(args,**kw):
    return sp.run(list(map(str,args)),check=True,capture_output=True,timeout=90,**kw)
def sha(b):return hashlib.sha256(b).hexdigest()
r=json.loads((p/"inputs.json").read_bytes());head=cmd(["git","-C",project,"rev-parse","HEAD"]).stdout.decode().strip()
assert head==r["head"]
g=(p/"generated.c").read_bytes();source=(p/"source.c").read_bytes()
assert sha(g)==r["generated"] and sha(source)==r["source"]
actual=(project/r["path"]).read_text().split(", "+r["name"]+") {",1)[1].split('R"C(',1)[1].split(')C"',1)[0]
assert actual==source.decode()
api=(project/"unittests/lift/HighCHostExecution.h").read_text()
assert api.count("neverd::test::appendHostCLinkFlags(HostArgs);")==1
main="""
extern int ref_halfint(int);
int main(void) {
  unsigned seen = 0;
  for (unsigned bits = 0; bits < 65536; ++bits) {
    unsigned exponent = (bits >> 10) & 31;
    if (exponent == 31) continue;
    int magnitude = 0;
    if (exponent >= 15) {
      unsigned significand = 1024 + (bits & 1023);
      magnitude = exponent >= 25 ? (int)(significand << (exponent - 25))
                                 : (int)(significand >> (25 - exponent));
    }
    int expected = bits & 32768 ? -magnitude : magnitude;
    if (ref_halfint((int)bits) != expected) return 1;
    if (halfint((int)bits) != expected) return 2;
    ++seen;
  }
  return seen != 63488;
}
"""
win=os.name=="nt"
host=["-arch","x86_64","-isysroot",cmd(["xcrun","--show-sdk-path"]).stdout.decode().strip()] if sys.platform=="darwin" else []
with TemporaryDirectory(prefix="neverd-binary16-finite-") as td:
    d=Path(td);exe=d/"half.exe";(d/"host.c").write_text(g.decode()+main);(d/"reference.c").write_text(source.decode().replace("halfint(","ref_halfint("))
    cmd([cc,*host,"-std=gnu11","-O0","-fno-strict-aliasing","-c","reference.c","-o","reference.o"],cwd=d)
    if win:
        broken=sp.run([cc,"-std=gnu11","-O2","-fno-strict-aliasing","host.c","reference.o","-o",exe],cwd=d,capture_output=True,timeout=60)
        assert broken.returncode!=0 and b"__extendhfsf2" in broken.stdout+broken.stderr,broken
    runs={}
    for level in ("-O0","-O2"):
        cmd([cc,*host,"-std=gnu11",level,"-fno-strict-aliasing","host.c","reference.o","-o",exe,*(["--rtlib=compiler-rt"] if win else [])],cwd=d)
        runs[level]=cmd([exe],cwd=d).returncode
    source_program=(d/"host.c").read_text()
    (d/"host.c").write_text(source_program.replace("halfint((int)bits) != expected) return 2","halfint((int)bits) != expected + 1) return 2"))
    cmd([cc,*host,"-std=gnu11","-O2","-fno-strict-aliasing","host.c","reference.o","-o",exe,*(["--rtlib=compiler-rt"] if win else [])],cwd=d)
    control=sp.run([exe],cwd=d,capture_output=True,timeout=15).returncode;assert control==2
out.mkdir(parents=True,exist_ok=True)
data=dict(head=head,inputs=sha((p/"inputs.json").read_bytes()),compiler=cmd([cc,"--version"]).stdout.decode().splitlines()[0],host=platform.platform(),
          complete_finite_encodings=63488,runs=runs,mutation=control,unlinked_builtin="__extendhfsf2" if win else None)
(out/"replay.json").write_text(json.dumps(data,indent=2)+"\n")
print("Compared 63,488 finite encodings at O0 and O2, mutation exit",control,flush=True)
