from pathlib import Path
import json
p=Path(__file__).resolve().parent
rd=lambda f:json.loads(f.read_bytes())
r=rd(p/'native-run.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
h,=list((p/'native').iterdir())
q=rd(h/'complete.json')
assert q['complete'] and rd(h/'cleanup.json')['removed']
suite=rd(h/'suite.json')
assert suite['stale_row']==4
stages=q['results']
a,b=(stages[k] for k in ('base','isolated'))
assert a.keys()==b.keys() and len(a)==8
for name,original in a.items():
    z=b[name]
    assert all(z[k]==original[k] for k in ('vex','records','signatures','archive'))
    expected=name in ('mixed-static','mixed-static-gc')
    assert ('__wrap_X86_get_op_access' in z['direct'])==expected
print(suite)
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,suite=suite,configs=len(a),results=b),indent=2)+'\n')

