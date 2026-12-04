from pathlib import Path
import json

p = Path(__file__).resolve().parent
rd = lambda file: json.loads(file.read_bytes())
run = rd(p/'native-run.json')
assert run['conclusion'] == 'success' and run['head_sha'] == (p/'native-revision.txt').read_text().strip()
source = rd(p/'source.json')['base']
expected = rd(p/'record-reference.json')
hosts = {}
for h in (p/'native').iterdir():
    end, proof, clean = rd(h/'complete.json'), rd(h/'line-proof.json'), rd(h/'cleanup.json')
    assert end['complete'] and end['source'] == source and clean['removed']
    assert end['archive'] == expected['archive'] and end['executable'] == expected['score_program']
    rows = rd(h/'output-cost.json')
    assert len(rows) == 8 and set(proof)=={'X86_reg_access'} and proof['X86_reg_access']['source_map_verified']
    for key, row in rows.items():
        case, mode, api = key.split('/')
        others = rows['/'.join((case, mode, 'capstone' if api == 'private' else 'private'))]
        assert all(a[:3] == b[:3] for a,b in zip(row['oracle'], others['oracle']))
        assert row['focused'] == sum(v['Ir'] for v in row['by_category'].values())
        assert row['focused'] == sum(v['events']['Ir'] for v in row['pcs'])
        assert all(not item['frames'] or proof[item['owner']]['source_map_verified'] for item in row['pcs'])
        assert api != 'capstone' or row['focused'] > 0
        row['hot_pcs'] = sorted(row.pop('pcs'), key=lambda v: -v['events']['Ir'])[:18]
    hosts[h.name] = dict(rows=rows, mapping={k:v['source_map_verified'] for k,v in proof.items()}, cleanup=clean)
assert len(hosts) == 2
a,b = hosts.values()
for k, left in a['rows'].items():
    right = b['rows'][k]
    assert left['oracle'] == right['oracle'] and left['focused'] == right['focused']
    assert {s:v['Ir'] for s,v in left['by_category'].items()} == {s:v['Ir'] for s,v in right['by_category'].items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True, overall_goal_complete=False, run=run, executable=expected['score_program'],
    hosts=hosts, source=source, is_measurement=True), indent=2)+'\n')
