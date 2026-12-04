from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(p/'native-run.json');src=rd(p/'source.json')['base'];ref=rd(p/'record-reference.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={}
for h in (p/'native').iterdir():
 q=rd(h/'complete.json');c=rd(h/'cleanup.json');v=rd(h/'lengths.json')
 assert q['complete'] and c['removed'] and q['source']==src and q['archive']==ref['archive'] and q['executable']==ref['score_program'] and len(v)==36
 hosts[h.name]=dict(rows=v,cleanup=c)
a,b=hosts.values();assert a['rows']==b['rows']
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=run,source=src,program=ref['score_program'],hosts=hosts),indent=2)+'\n')
