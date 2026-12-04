from pathlib import Path
import json
r=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(r/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(r/'native-revision.txt').read_text().strip()
hosts={};baseline=None
for h in (r/'native').iterdir():
    j=rd(h/'complete.json');isa=j['isa'];obs=rd(h/'counts.json');linked=rd(h/'linked.json');ref=rd(r/'base-images.json')[isa];clean=rd(h/'cleanup.json')
    assert clean['removed'] and j['keys']==len(obs)==56 and j['archives']['0']==linked['archive']==ref['archive'] and linked['program']==ref['score_program']
    visible={k:(v['summary'],{form:n[0] for form,n in v['rows'].items()}) for k,v in obs.items()}
    assert baseline is None or baseline==visible
    baseline=visible;out={}
    for k,v in obs.items():
        case,api,mode=k.split('/')
        assert visible[k]==visible[case+'/public/'+mode]
        rows={f:n for f,n in v['rows'].items() if f!='(invalid)'}
        sums=[sum(x[i] for x in rows.values()) for i in range(6)]
        assert sums[0]==v['summary'][0] and all(x[4]+x[5]<=x[3]<=x[0] for x in rows.values())
        out[k]=dict(operand_recipes=sorted(v['recipes'].items(),key=lambda item:-item[1][0])[:35],accepted=sums[0],rejected=v['summary'][1],outer_miss=sums[1],inner_32=sums[2],full=sums[3],ready=sums[4],translation=sums[5],top_full=sorted(((f,x) for f,x in rows.items() if x[3]),key=lambda z:-z[1][3])[:20],top_translation=sorted(((f,x) for f,x in rows.items() if x[5]),key=lambda z:-z[1][5])[:20])
    hosts[h.name]=dict(cases=out,cleanup=clean,archive=ref['archive'],instrumented=j['archives']['1'])
assert len(hosts)==2 and len({json.dumps(v['cases'],sort_keys=True) for v in hosts.values()})==1
(r/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=run,source=rd(r/'source.json'),hosts=hosts),indent=2)+'\n')

