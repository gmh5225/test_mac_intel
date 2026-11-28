from pathlib import Path
import json,statistics
r=Path(__file__).resolve().parent;rd=lambda p:json.loads(p.read_bytes());run=rd(r/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(r/'native-revision.txt').read_text().strip()
hosts={};timed={}
for h in sorted((r/'native').iterdir()):
    prof=rd(h/'profile-result.json');done=rd(h/'complete.json');clean=rd(h/'cleanup.json')
    assert prof['complete'] and done['complete'] and clean['removed'] and rd(h/'profile-cleanup.json')['removed'] and prof['source']==rd(r/'scoped.json')
    hosts[h.name]=dict(profile=prof,cleanup=clean)
    for profile,c in prof['profiles'].items():
        if profile=='single-debug' or c['active']:continue
        assert c['hashes']['base']==c['hashes']['scoped'],(h.name,profile,{k:[n for n,z in a.items()if z!=c['sections']['base'].get(n)]for k,a in c['sections'].items()})
    if done['active']:
        val=rd(h/'aarch64-defaults-evidence.json');z=rd(h/'local-pairs.json');assert len(z)==24 and len(val['inputs'])==8 and '4194304 inputs' in val['formal']
        hosts[h.name].update(evidence=val,local_result=rd(h/'local-result.json'))
        timed[h.name]=z
assert len(hosts)==7 and len(timed)==2
names=list(timed);samples=hosts[names[0]]['evidence']['inputs']
assert {k:v['text_sha256']for k,v in samples.items()}=={k:v['text_sha256']for k,v in hosts[names[1]]['evidence']['inputs'].items()}
results={}
for key in timed[names[0]]:
    rows=[v[key]for v in timed.values()];dirs={z['direction']for z in rows}
    results[key]=dict(repeated=dirs.pop()if len(dirs)==1 else 0,cpu_medians=[z['ratios']['base/candidate'][0][0]for z in rows],wall_medians=[z['ratios']['base/candidate'][1][0]for z in rows])
report=dict(complete=True,run=run,source=rd(r/'scoped.json'),broad=rd(r/'broad.json'),hosts=hosts,results=results,repeat_gains=[k for k,v in results.items()if v['repeated']==1],repeat_losses=[k for k,v in results.items()if v['repeated']==-1])
for f in ('resident-scope-results','decision','native-review'):(r/(f+'.json')).write_text(json.dumps(report,indent=2)+'\n')
print(report['repeat_gains'],report['repeat_losses'])

