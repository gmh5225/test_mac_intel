"""Exercise the exact generated C and the native C trap handler, then localize any bank-result divergence."""
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,os,platform,re,shutil,subprocess as sp,sys
here=Path(__file__).resolve().parent
inputs=here/"inputs"
out=Path(sys.argv[1]).resolve();out.mkdir(parents=True,exist_ok=True)
meta=json.loads((here/"inputs.json").read_bytes())
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
for name,v in meta["inputs"].items():assert sha(inputs/name)==v
def compile_(args,log):
    r=sp.run(list(map(str,args)),capture_output=True,timeout=90)
    (out/(log+".txt")).write_bytes(r.stdout+r.stderr)
    return r.returncode
def run(exe,args=()):
    r=sp.run([exe,*args],capture_output=True,timeout=20);return dict(code=r.returncode,out=r.stdout.decode(errors="replace"),err=r.stderr.decode(errors="replace"))
ccname=sys.argv[2] if len(sys.argv)>2 else "clang";cc=shutil.which(ccname) or ccname
res=dict(compiler=sp.check_output([cc,"--version"],text=True).splitlines()[0],platform=platform.platform(),source=meta["inputs"],noise={},trap={},bank={})
with TemporaryDirectory(prefix="neverd-host-c-runtime-") as t:
    d=Path(t);suffix=".exe" if os.name=="nt" else ""
    signal=d/"trap.c";signal.write_text("""#include <signal.h>
#include <stdlib.h>
static void expected_trap(int sig) { _Exit(0); }
int main(int argc, char **argv) {
  signal(SIGILL, expected_trap);
#ifdef SIGTRAP
  signal(SIGTRAP, expected_trap);
#endif
  if(argc == 1) __builtin_trap();
  return 1;
}
""")
    for opt in ("-O0","-O2"):
        e=d/("probe"+suffix);flags=[cc,"-std=c11",opt,"-fno-strict-aliasing","-fno-inline"]
        assert compile_([*flags,"-Wno-error=deprecated-non-prototype",inputs/"noise.c","-o",e],opt+"-noise")==0
        warnings=out/(opt+"-noise.txt");r=run(e);assert r["code"]==0
        res["noise"][opt]=dict(warning_bytes=warnings.stat().st_size,warning_sha=sha(warnings),exit=r["code"])
        assert compile_([*flags,signal,"-o",e],opt+"-trap")==0
        actual=run(e);falls=run(e,["no-trap"])
        res["trap"][opt]=dict(trap=actual,falls_through=falls)
        for tag in ("oracle","trace"):
            log=opt+"-bank-"+tag
            code=compile_([*flags,"-fsanitize=undefined","-fsanitize-trap=all",inputs/"bank-before.ll",inputs/"bank-after.c",inputs/("bank-"+tag+".c"),"-o",e],log)
            res["bank"][log]=dict(compile=code,**(run(e) if not code else {}))
(out/"quick.json").write_text(json.dumps(res,indent=2)+"\n")
print(res,flush=True)
assert all(r["trap"]["code"]==0 and r["falls_through"]["code"]==1 for r in res["trap"].values())
assert all(r["compile"]==0 and r["code"]==0 for r in res["bank"].values()),res["bank"]
