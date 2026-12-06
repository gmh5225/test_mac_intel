from pathlib import Path
import json
import statistics

p=Path(__file__).resolve().parent
rd=lambda f:json.loads(f.read_bytes())
run=rd(p/"native-run.json")
assert run["conclusion"]=="success"
hosts={}
for h in sorted((p/"native").iterdir()):
    end=rd(h/"complete.json")
    assert end["complete"] and end["isa"]=="x86_64" and rd(h/"cleanup.json")["removed"]
    assert all(item["identical_loaded_sections_except_control"] for item in rd(h/"layout-proof.json").values())
    cpu=next(x["data"] for x in rd(h/"cpu.json")["lscpu"] if x["field"]=="Model name:")
    timings=rd(h/"held-out-timings.json")
    rows={}
    for k,z in timings.items():
        a="base/capstone";b="entry/capstone"
        values=[100*(v[a+s][1]/v[b+t][1]-1) for v in z["blocks"] for s in ("","-copy") for t in ("","-copy")]
        rows[k]=round(statistics.median(values),3)
    hosts[h.name]=dict(cpu=cpu,percent=rows)
assert len(hosts)==2
result=dict(complete=True,same_code_layout=True,qualified=False,diagnostic=True,run=run,hosts=hosts)
(p/"decision.json").write_text(json.dumps(result,indent=2)+"\n")
print(hosts,flush=True)

