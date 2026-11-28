from pathlib import Path
import json,statistics,collections
r=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(r/'native-run.json');assert run['conclusion']=='success' and run['head_sha']==(r/'native-revision.txt').read_text().strip()
hosts={};obs={};rank={}
for h in sorted((r/'native').iterdir()):
    clean=rd(h/'cleanup.json');complete=rd(h/'complete.json');linked=rd(h/'linked.json');assert clean['removed'] and complete['complete'] and complete['source']==linked['source']==rd(r/'tree.json') and complete['iced']==rd(r/'experiment.json')['iced_revision']
    hosts[h.name]=dict(isa='aarch64' if 'arm' in h.name else 'x86_64',cleanup=clean,linked=linked)
    data=rd(h/'intact-windows.json');assert len(data)==8
    pmu=rd(h/'window-pmu.json');assert 'whole'in pmu
    events={}
    for panel,v in pmu.items():
        counters={}
        for group,blocks in v['events'].items():
            assert len(blocks)==9
            for event in blocks[0]['private']:
                num=[o['private'][event] for o in blocks];den=[o['fast'][event]for o in blocks]
                if min(den)>0:counters[event]=statistics.median(a/b for a,b in zip(num,den))
        events[panel]=dict(records=v['records'],relative_to_fast=counters)
    hosts[h.name]['pe32_text_counters']=events
    for case,entry in data.items():
        assert entry['windows']==64 and entry['control']['whole']==entry['control']['all-cuts']
        assert entry['unchanged_records']==entry['parts']['whole']['records']==entry['parts']['all-cuts']['records']
        results={}
        for key,row in entry['parts'].items():
            assert len(row['blocks'])==13 and row['reps']>0
            per_instr={tag:[statistics.median(v[tag][i]/(2*row['reps']*row['records'])for v in row['blocks'])for i in range(2)] for tag in ('private','private+copy','fast','fast+copy')}
            pairs=[]
            for a in ('private','private+copy'):
                for b in ('fast','fast+copy'):
                    for i in range(2):
                        values=sorted(v[b][i]/v[a][i] for v in row['blocks']);pairs.append([values[2],values[6],values[-3]])
            results[key]=dict(attempts=row['records'],spans=row['spans'],fast_over_capstone=[min(v[1]for v in pairs),max(v[1]for v in pairs)],direction=int(all(v[0]>1 for v in pairs))-int(all(v[-1]<1 for v in pairs)),ns=per_instr)
        obs.setdefault(case,{})[h.name]=dict(results=results,groups=entry['groups'],changed_route=entry['changed_route'])
assert collections.Counter(v['isa']for v in hosts.values())=={'x86_64':2,'aarch64':2}
for case,rows in obs.items():
    rank[case]={}
    for isa in ('x86_64','aarch64'):
        hs=[h for h,z in hosts.items()if z['isa']==isa];state={}
        assert set(rows[hs[0]]['results'])==set(rows[hs[1]]['results'])
        for k in rows[hs[0]]['results']:
            res=[rows[h]['results'][k]for h in hs];assert res[0]['attempts']==res[1]['attempts']
            state[k]=dict(attempts=res[0]['attempts'],ratios=[min(v['fast_over_capstone'][0]for v in res),max(v['fast_over_capstone'][1]for v in res)],repeated_direction=res[0]['direction']if res[0]['direction']==res[1]['direction']else 0)
        rank[case][isa]=state
z=dict(complete=True,release=False,run=run,source=rd(r/'tree.json'),hosts=hosts,whole_and_windows=rank,details=obs,method='Original runner, no timers inside the decode loop. All-cuts control has the same records and values on both engines as original extents. The category panels cover complete 64-instruction windows only and preserve their original order and addresses.')
for f,vals in [('zlib-window-costs',z),('decision',z),('native-review',{k:v for k,v in z.items()if k!='details'})]:(r/(f+'.json')).write_text(json.dumps(vals,indent=2)+'\n')

