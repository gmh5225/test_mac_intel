from collections import Counter
from pathlib import Path
import json

p = Path(__file__).resolve().parent
rd = lambda path: json.loads(path.read_bytes())
control = rd(next(p.parent.glob("round6818-*/decision.json")))["observations"]
run = rd(p/"native-run.json")
assert run["conclusion"]=="success" and run["head_sha"]==(p/"native-revision.txt").read_text().strip()
same = None
summaries = {}
hosts = {}
for h in (p/"native").iterdir():
    evidence = rd(h/"counts.json")
    complete = rd(h/"complete.json")
    assert complete["complete"] and complete["keys"] == len(evidence) == 14 and rd(h/"cleanup.json")["removed"]
    assert same is None or evidence==same
    same=evidence
    for key,v in evidence.items():
        before=control[key]
        assert v["sites"]==before["sites"]
        by_pair, by_full, full_names = Counter(), Counter(), Counter()
        for line,n in v["chains"].items():
            full,name,chain=line.split()
            sites=chain.split(",") if chain!="-" else []
            if len(sites)>1:
                by_pair[chain]+=n
                if full=="1": by_full[chain]+=n
            if full=="1": full_names[name]+=n
        assert sum(full_names.values())==before["full_decode"]
        assert sum(by_pair.values())==before["repeated_records"]
        summaries[key]=dict(repeated=dict(by_pair.most_common()),repeated_then_full=dict(by_full.most_common()),full_mnemonics=dict(full_names.most_common()))
    hosts[h.name]=complete["archives"]
assert len(hosts)==2
(p/"decision.json").write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=run,source=rd(p/"source.json")["base"],summaries=summaries,hosts=hosts),indent=2)+"\n")

