from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');prior=rd(next(p.parent.glob('round7272-*/decision.json')))
assert r['head_sha']==(p/'native-revision.txt').read_text().strip() and r['conclusion']=='success'
hosts={}
for h in (p/'native').iterdir():
    v=rd(h/'complete.json');ident=v['host']+'/'+v['profile'];old=prior['hosts'][ident]
    assert v['complete'] and v['commit']==s['rev']==prior['source'] and rd(h/'cleanup.json')['removed']
    expected={k:1 for k,t in old['failures'].items() if t['result']==6 and t['arch']=='X86'}
    assert v['rejections']==expected and not v['failures'],(ident,v['rejections'],v['failures'])
    assert len(v['subsequent'])==1159 and set(v['stats'])==set(s['arches']) and all(z['cases']==z['passed'] for z in v['stats'].values())
    assert all(t[0]==t[1] for t in v['trailing'].values()) and v['trailing']==old['trailing']
    sizes={name:sum(t[pos] for t in v['subsequent'].values()) for name,pos in [('disabled',0),('reenabled',1)]}
    sizes['enabled']=sum(z['insns'] for z in v['stats'].values())
    hosts[ident]=dict(phases=sizes,rejected=v['rejections'],cases=len(v['subsequent']),cleanup=rd(h/'cleanup.json'),records=v['stats'],residual_bytes=v['trailing'])
assert set(hosts)==set(prior['hosts'])
for cpu in ('x86_64','aarch64'):
    assert len(hosts[cpu+'/diet']['rejected'])==6 and not hosts[cpu+'/full']['rejected']
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=s['rev'],run=r,architectures=23,cases=1159,hosts=hosts),indent=2)+'\n')

