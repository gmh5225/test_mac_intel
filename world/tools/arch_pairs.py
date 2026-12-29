"""Compare next, #35 and #35+#36. Extra 16-bit iced comparisons run
separately. Check all output storage including padding outside the timer."""
import hashlib, itertools, json, subprocess, sys
from pathlib import Path
from statistics import median

EV=Path("evidence")
expected=json.loads(Path("tools/arch_expected.json").read_bytes())
extra=json.loads((EV/"extra.json").read_bytes())
assert len(expected)==34 and len(extra)==12 and set(extra)<=set(expected)
targets={}
for name,sha in expected.items():
    f=Path("samples")/(name+".text")
    assert f.is_file() and f.stat().st_size>0 and hashlib.sha256(f.read_bytes()).hexdigest()==sha,name
    if name in extra:
        arch,size,own=extra[name]
        assert f.stat().st_size==size and own==sha
    elif name.startswith(("i386-","putty-pe32","scalar32")):arch="x32"
    elif name.startswith(("amd64-","putty-amd64","scalar64","simd64-")):arch="x64"
    else:arch=name.split("-")[0]
    targets[name]=(arch,str(f))
(EV/"checked.json").write_text(json.dumps(targets,indent=2))
arch_id={"arm64":"a64","armel":"a32","armhf":"t32","ppc64el":"ppc","riscv64":"rv64"}
caps=["next","isolated","word"]
def run(cmd):
    return subprocess.check_output(cmd,text=True,timeout=180)
def trial(key,who,mode,count):
    arch,path=targets[key]
    arch=arch_id.get(arch,arch)
    exe="build/world-"+(who if who in caps else "next")
    label="capstone" if who in caps else who
    d=json.loads(run([exe,label,arch,mode,str(count),path]))
    assert (d["arch"],d["lib"],d["mode"])==(arch,label,mode)
    assert d["ok"] and d["bytes"]==Path(path).stat().st_size
    assert count==0 or d["repeats"]==count
    assert min(d[k] for k in ("repeats","cpu_ns","wall_ns"))>0
    return d
def counts(d):return tuple(d[f] for f in ("bytes","ok","bad","sum"))
def replay(key):
    arch,path=targets[key]
    def call(who,kind):
        ret=run([f"build/{who}/{kind}",arch,path]).splitlines()
        assert len(ret)==8 and [int(row.split()[2]) for row in ret]==list(range(8))
        return ret
    ref=call("next","records")
    for who in caps[1:]:
        data=call(who,"records")
        assert ref==data,(key,who,ref,data)
    stale=call("next","stale")
    assert stale==call("isolated","stale"),key
    return {"sample":key,"oracle":ref,"before":stale}
def append(f,data):
    with (EV/f).open("a") as out:print(json.dumps(data,sort_keys=True,separators=(",",":")),file=out)
for name in targets:
    rec=replay(name)
    append("records.jsonl",rec)
    print("checked",name,"old and fresh differ",sum(a!=b for a,b in zip(rec["before"],rec["oracle"])),flush=True)
    if targets[name][0]=="x16":
        rows={who:counts(trial(name,who,"boundaries",1)) for who in caps+["iced"]}
        assert len({rows[w] for w in caps})==1
        append("paths.jsonl",{"sample":name,**rows})
        print("16-bit traversal",name,rows,flush=True)
# Every ordered pair is equally represented, every position equally often;
# both halves are complete cycles. Pair counts fixed before collecting data.
def compare(key,mode,group,who,reps):
    control={w:trial(key,w,mode,0) for w in who}
    assert len({counts(control[w])for w in who if w in caps})==1
    step=min(v["cpu_ns"]/v["repeats"]for v in control.values())
    n=max(1,min(1000000,round(100000000/step)))
    orders=list(itertools.permutations(who))
    assert reps%(2*len(orders))==0
    assert len(who) in (2,3)
    runs=[]
    for visit in range(reps):
        order=orders[visit%len(orders)]
        result={}
        for label in order:
            r=trial(key,label,mode,n)
            assert counts(r)==counts(control[label]),(key,mode,label,r,control[label])
            result[label]=r
        runs.append([order,result])
    append("measure.jsonl",dict(sample=key,mode=mode,group=group,n=n,control=control,runs=runs))
    print(group,key,mode,n,reps,*(f"{w} = {median(x[w]['cpu_ns']/n for _,x in runs):.0f}" for w in who),flush=True)
for name in targets:
    for mode in ("scan","format","detail"):
        compare(name,mode,"product",caps,24 if name in extra else 12)
        if targets[name][0]=="x16":
            compare(name,mode,"iced",["word","iced"],24)
            if mode=="detail":
                compare(name,mode,"iced-info",["word","iced-info"],24)
print("all done",len(targets),flush=True)
