"""Measure all three complete CLI builds on identical paths using the same native fork linker and input objects."""
from elftools.elf.elffile import ELFFile
from pathlib import Path
from tempfile import TemporaryDirectory
from time import perf_counter
from zipfile import ZipFile
import hashlib,json,os,platform,random,shutil,statistics,subprocess as sp,sys
here=Path(__file__).resolve().parent
def read(f):return json.loads(f.read_bytes())
def digest(f):
    with f.open("rb") as h:return hashlib.file_digest(h,"sha256").hexdigest()
def image(f):
    h=hashlib.sha256()
    with f.open("rb") as s:
        elf=ELFFile(s)
        for seg in elf.iter_segments():
            if seg["p_type"]=="PT_LOAD":
                h.update(str((seg["p_vaddr"],seg["p_flags"],seg["p_memsz"])).encode())
                h.update(seg.data())
    return h.hexdigest()
win=os.name=="nt";mac=sys.platform=="darwin"
if win:
    from neverd_windows_child_cpu import child_cpu
    peak_unit=None
else:
    import resource
    def child_cpu():
        u=resource.getrusage(resource.RUSAGE_CHILDREN);return u.ru_utime+u.ru_stime
    peak_unit="bytes"
suffix=".exe" if win else ""
data,kit,installs,out=(Path(n).resolve() for n in sys.argv[1:5]);heads=read(data/"fixture.json")
pack=data/"fixtures.zip";assert digest(pack)==heads["assets"]
expected_image=read(data/"images.json")
driver=kit/("ld.lld"+suffix);version=sp.check_output([driver,"--version"],text=True).strip()
assert heads["fork"] in version
tags={"original":heads["base"],"compact":heads["compact"],"candidate":heads["head"]}
library="neverd.dll" if win else ("libneverd.dylib" if mac else "libneverd.so")
receipts={k:read(installs/k/"source.json") for k in tags}
for k,r in receipts.items():
    assert (r["neverd"],r["llvm"],r["sdk"])==(tags[k],heads["fork"],"neverd-llvm-v23.0.0-r23")
    assert r["dependencies"]==receipts["original"]["dependencies"]
    assert all(digest(installs/k/n)==v for n,v in r["files"].items())
    assert r["files"][library]==receipts["original"]["files"][library]
clifile="neverd"+suffix
assert len({r["files"][clifile] for r in receipts.values()})==3
records=[];refs={};shapes={"small":[],"large":[]}
with TemporaryDirectory(prefix="neverd-native-input-") as td,ZipFile(pack) as z:
    root=Path(td);slot=root/"bin";slot.mkdir()
    for n in receipts["original"]["files"]:
        if n!=clifile:shutil.copy2(installs/"original"/n,slot/n)
    env=dict(os.environ,PATH=str(slot)+os.pathsep+os.environ["PATH"])
    if not win:env["DYLD_LIBRARY_PATH" if mac else "LD_LIBRARY_PATH"]=str(slot)
    bins={}
    for k in tags:
        bins[k]=root/(k+suffix);shutil.copy2(installs/k/clifile,bins[k])
    bins["repeat"]=bins["original"]
    cli=slot/clifile
    def install(tag):
        if cli.exists() and cli.samefile(bins[tag]):return
        tmp=slot/("next"+suffix);os.link(bins[tag],tmp);os.replace(tmp,cli)
    for k in tags:
        install(k)
        enabled=dict(env)
        if not win:enabled["DYLD_PRINT_LIBRARIES" if mac else "LD_DEBUG"]="1" if mac else "libs"
        q=sp.run([cli,"--version"],env=enabled,check=True,text=True,capture_output=True)
        if not win:assert any(str(slot) in line and "libneverd" in line for line in q.stderr.splitlines())
    for case,files in heads["files"].items():
        d=root/case;d.mkdir();shapes[case.split("-",1)[0]].append(case)
        for name,h in files.items():
            f=d/name;f.write_bytes(z.read(case+"/"+name));assert digest(f)==h
        m=read(d/"manifest.json");group={}
        for role in ("original","section","inplace"):
            layout=m["sectionLayout"] if role=="section" else m["layout"]
            obj=[n if role=="original" or n!=m["original"] else m["replacement"] for n in m["objects"]]
            f=d/(role+".elf")
            sp.run([driver,"-static","-T",layout,"-o",f,*obj],cwd=d,check=True)
            assert image(f)==expected_image[case][role],(case,role)
            group[role]=digest(f)
        refs[case]=group
    def samples(label,kind,mode):
        install(label)
        times=[];rss=[]
        batch=shapes[kind]
        if win:batch=batch*((8+len(batch)-1)//len(batch))
        for case in batch:
            d=root/case;dest=d/"published"
            argv=[cli,"patch",d/"original.elf","--relink="+str(d/"manifest.json"),"--linker-path="+str(driver),"--mode="+mode,"-o",dest]
            cpu=child_cpu();tic=perf_counter()
            with sp.Popen(argv,env=env,stdout=sp.DEVNULL,stderr=sp.DEVNULL) as child:
                if win:
                    status=child.wait()
                else:
                    pid,status,use=os.wait4(child.pid,0);assert pid==child.pid
                    status=os.waitstatus_to_exitcode(status);child.returncode=status
                    rss.append(use.ru_maxrss*(1 if mac else 1024))
                times.append([child_cpu()-cpu,perf_counter()-tic])
            assert status==0 and digest(dest)==refs[case][mode],(case,mode,status)
        return dict(cpu=sum(x[0] for x in times),wall=sum(x[1] for x in times),peak=max(rss) if rss else None)
    names=["original","candidate","repeat","compact"]
    pairs=[(k,m) for k in ("small","large") for m in ("section","inplace")]
    for k,m in pairs:
        for n in names:samples(n,k,m)
    balanced=[(0,1,3,2),(1,2,0,3),(2,3,1,0),(3,0,2,1)]
    rng=random.Random(20261130)
    for phase in range(2):
        for block in range(8):
            designs={pair:rng.sample(balanced,4) for pair in pairs}
            for j in range(4):
                for k,m in (pairs if (j+block)%2 else pairs[::-1]):
                    order=[names[i] for i in designs[(k,m)][j]]
                    records.append(dict(phase=phase,block=block,case=k,mode=m,order=order,samples={n:samples(n,k,m) for n in order}))
        print("Finished phase",phase,flush=True)
def write(target,data):
    t=target.with_suffix(".writing");t.write_text(json.dumps(data,indent=2)+"\n");t.replace(target)
out.mkdir(parents=True,exist_ok=True)
write(out/"results.json",dict(host=platform.platform(),source=digest(Path(__file__)),fork=heads["fork"],inputs=heads["assets"],driver=digest(driver),version=version,
     tags=tags,compiled=receipts,refs=refs,images=expected_image,peak_unit=peak_unit,rounds=64,raw=records))
