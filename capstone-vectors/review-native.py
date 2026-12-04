from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');source=rd(p/'source.json')['base'];hosts={}
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
for h in (p/'native').iterdir():
    v=rd(h/'complete.json');assert v['complete'] and v['source']==source and rd(h/'cleanup.json')['removed'] and len(v['counts'])==84
    assert v['images']['0']['archive']==rd(p/'measured-base.json')['archive'] and v['images']['0']!=v['images']['1']
    hosts[h.name]=v
assert len(hosts)==2 and len({json.dumps(v,sort_keys=True) for v in hosts.values()})==1
v=next(iter(hosts.values()));out={}
for k,t in v['counts'].items():
    scan=t[4:16];full=t[16:]
    out[k]=dict(records=t[0],invalid=t[1],full_entries=t[3],paired_disp8=[scan[4],full[4]],paired_disp32=[scan[8],full[8]],truncated=sum(z[i] for z in (scan,full) for i in (1,5,9)),mod0_sib_disp32=scan[3]+full[3])
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=source,run=r,hosts=list(hosts),images=v['images'],counts=out),indent=2)+'\n')
