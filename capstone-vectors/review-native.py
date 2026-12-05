from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');s=rd(p/'source.json');meta=rd(p/'pe-inputs.json');hosts={}
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');c=rd(h/'census.json');profiles=rd(h/'profiles.json')
    assert q['complete'] and q['source']==s and q['inputs']==meta and rd(h/'cleanup.json')['removed'] and q['profiled']==len(profiles)==4
    assert q['streams']==len(c)==48
    for k,v in c.items():
        name,syntax,api,stage,detail=k.split('/')
        assert sum(t[0] for t in v['functions'].values())==v['total'] and sum(t[1] for t in v['functions'].values())==v['full']==sum(v['mnemonics'].values())==sum(t[-1] for t in v['shapes'])
        assert set(v['functions'])=={t[-1] for t in meta['sets'][name]['symbols']}
    short={}
    for key,v in profiles.items():
        name,syntax=key.split('/');active='records' if syntax=='intel' else 'att';rel=c['/'.join((name,syntax,'capstone',active,'1'))]
        assert v['symbol_records']==rel['functions'][v['symbol']] and len({tuple(z['domain']) for z in v['engines'].values()})==1
        short[key]=dict(actual_full=rel['full'],records=rel['total'],top_mnemonics=list(rel['mnemonics'].items())[:10],worst=v['symbol'],guest_instructions={t:z['per_record'] for t,z in v['engines'].items()})
    hosts[q['isa']]=dict(summary=short,archives=q['archives'],cleanup=rd(h/'cleanup.json'))
assert set(hosts)=={'x86_64','aarch64'}
(p/'decision.json').write_text(json.dumps(dict(complete=True,source=s,run=r,hosts=hosts),indent=2)+'\n')

