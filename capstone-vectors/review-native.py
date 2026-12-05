from collections import Counter
from pathlib import Path
import json

p=Path(__file__).resolve().parent
read=lambda f:json.loads(f.read_bytes())
run=read(p/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
ref=read(p/'source.json');dll=read(p/'pe-inputs.json')['dll']
by_isa={};common=None
for directory in sorted((p/'native').iterdir()):
    q=read(directory/'complete.json');c=read(directory/'census.json');prof=read(directory/'profiles.json')
    assert q['complete'] and q['source']==ref and q['inputs']==dll
    assert q['profile_count']==len(prof)==28 and q['census_count']==len(c)==16
    assert set(q['domains'])=={'libjpeg-pe32-sse2','libjpeg-pe32-avx2'} and read(directory/'cleanup.json')['removed']
    for name,domain in q['domains'].items():
        assert domain[0]==(11123 if name.endswith('sse2') else 8113) and domain[1]==0
    short={}
    for key,info in c.items():
        counts=Counter();owners=Counter()
        for encoding,name,shape,full,records in info['shapes']:
            if full:
                counts[(encoding,name,shape)]+=records
                owners[name]+=records
        assert sum(counts.values())==info['full_printer']
        short[key]=dict(records=info['records'],full=info['full_printer'],formats=info['format_calls'],digest=info['digest'],
                        top_forms=[[list(k),v] for k,v in counts.most_common(30)],mnemonics=owners,calls=info['formats'])
    semantic={k:[v['records'],v['digest']] for k,v in short.items()}
    if common is None:common=semantic
    assert common==semantic
    for name,v in prof.items():
        assert sum(n for n,_ in v['functions'])==v['total']>0 and v['domain']==q['domains'][name.split('/')[0]]
    by_isa[q['isa']]=dict(census=short,per_decode={k:v['per_record'] for k,v in prof.items()},functions={k:v['functions'][:20] for k,v in prof.items()},cleanup=read(directory/'cleanup.json'))
assert set(by_isa)=={'x86_64','aarch64'}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=ref,dll=dll,per_isa=by_isa),indent=2)+'\n')

