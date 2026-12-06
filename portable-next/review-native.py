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
assert suite['stale_row']==4 and suite['stale_record']==3
stages=q['results']
a,b=(stages[k] for k in ('base','isolated'))
assert a.keys()==b.keys() and len(a)==8
for name,original in a.items():
    z=b[name]
    assert all(z[k]==original[k] for k in ('vex','records'))
    expected=name in ('mixed-static','mixed-static-gc')
    changed={k for k in z['signatures'] if z['signatures'][k]!=original['signatures'][k]}
    raw_active=name in ('mixed-static','mixed-static-lld','mixed-static-gc')
    assert (changed <= {'X86Vex32Output.c'} if raw_active else not changed)
    assert (z['archive']!=original['archive'])==raw_active
    assert ('X86_decodeATT32Record' in z['direct'])==(name in ('mixed-static','mixed-static-gc'))
    assert ('RISCV_appendRegister' in z['direct'])==expected
    assert ('__wrap_X86_option' in z['direct'])==expected
# The raw archives above use the default linker at configuration time.
# The separate LLD-linked CMake client verifies the unaccelerated path.
assert b['mixed-static-lld']['archive']==b['mixed-static']['archive']
assert '__wrap_X86_option' not in b['mixed-static-lld']['direct']
print(suite)
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,suite=suite,configs=len(a),results=b),indent=2)+'\n')

