from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip();h,=(p/'native').iterdir();q=rd(h/'complete.json');assert q['complete'] and q['source']==rd(p/'source.json') and q['profiles']==24 and rd(h/'cleanup.json')['removed'];profiles=rd(h/'profile.json');out={}
for k,node in profiles.items():
    assert node['guest_instructions']==node['self_attribution']
    key,mode,stage=k.split('/');m=out.setdefault(key+'/'+mode,{});m[stage]=node['guest_instructions_per_decode']
for k,v in out.items():v['vex_memory_vs_fixed_percent']=round(100*(v['entry']/v['base']-1),3);v['register_immediate_vs_vex_memory_percent']=round(100*(v['records']/v['entry']-1),3)
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=q['source'],per_decode=out,profiles=profiles,cleanup=rd(h/'cleanup.json')),indent=2)+'\n')
