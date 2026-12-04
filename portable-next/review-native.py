from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/"source.json");run=rd(p/"native-run.json")
assert run["conclusion"]=="success" and run["head_sha"]==(p/"native-revision.txt").read_text().strip()
hosts={};active=0;debug=0
for h in sorted((p/"native").iterdir()):
    q=rd(h/"complete.json");cl=rd(h/"cleanup.json");assert q["complete"] and q["source"]==s and cl["removed"]
    before=q["results"]["base"];after=q["results"]["both"];assert set(before)==set(after)
    assert set(q['results'])=={'base','both'}
    for name,z in after.items():
        old=before[name];assert old["printer_modes"] and z["printer_modes"] and old["records"]==z["records"] and z["records"][0]==1572992 and z["records"][1]==1572864
        assert (z["flags"],z["storage"])==(old["flags"],old["storage"])
        if z["active"]: active+=1
        if name.endswith(("-debug","-relwithdebinfo")):debug+=1
    hosts[h.name]=dict(q,cleanup=cl)
configs=sum(len(h['results']['base']) for h in hosts.values());assert len(hosts)==8 and active==1 and debug==4 and configs==31
(p/"decision.json").write_text(json.dumps(dict(complete=True,overall_goal_complete=False,source=s,run=run,hosts=hosts,configurations=configs,debug_or_relwithdebinfo=debug),indent=2)+"\n")

