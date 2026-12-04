from pathlib import Path
import json
p=Path(__file__).resolve().parent
rd=lambda f:json.loads(f.read_bytes())
run=rd(p/'native-run.json');assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
host,=(p/'native').iterdir();report=rd(host/'complete.json');clean=rd(host/'cleanup.json')
assert report['complete'] and clean['removed'] and report['samples']>=425 and report['embench_instructions']==25
assert report['source']==rd(p/'source.json') and report['comparisons']['base/1']['different']>0
assert all(report['comparisons'][k+'/'+str(i)]['different']==0 for k in ('compact','separate') for i in (0,1))
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=run,source=rd(p/'source.json'),cleanup=clean,report=report),indent=2)+'\n')

