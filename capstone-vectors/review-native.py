from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');spec=rd(p/'source.json');official=rd(p/'pe-inputs.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};rows={}
def compare(blocks,left,right):
    rates=[];signs=[]
    for suffix in ('','-copy'):
        for other in ('','-copy'):
            for col in (0,1):
                v=sorted(100*(b[left+suffix][col]/b[right+other][col]-1) for b in blocks);assert len(v)==19
                rates.append(statistics.median(v));signs.append(1 if v[4]>0 else -1 if v[-5]<0 else 0)
    return dict(percent=round(statistics.median(rates),3),direction=signs[0] if len(set(signs))==1 else 0)
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==spec and q['inputs']==official and rd(h/'cleanup.json')['removed']
    b=rd(h/'boundaries.json');rr=rd(h/'records.json');assert set(b)==set(rr)==set(spec)
    assert all(b[t]==b['base'] and rr[t]==rr['base'] for t in spec) and sum(v[0] for v in b['base'].values())==100
    tt=rd(h/'held-out-timings.json');assert len(tt)==q['rows']==10
    hosts[h.name]=dict(q,cleanup=rd(h/'cleanup.json'))
    for key,data in tt.items():
        _,syntax,mode=key.split('/');candidate='scan' if mode=='0' else 'cursor' if syntax=='intel' else 'att'
        ref=['iced']+(['fast'] if syntax=='intel' and mode!='0' else [])
        pairs=[(left,t+'/'+api) for left in ref for t in ('base',candidate) for api in ('capstone','private')]+[('base/'+api,candidate+'/'+api) for api in ('capstone','private')]
        for a,b in pairs:rows.setdefault(a+' -> '+b,{}).setdefault(key,{})[h.name]=compare(data['blocks'],a,b)
assert len(hosts)==4
ranges={}
for isa in ('x86_64','aarch64'):
    selected=[h for h,q in hosts.items() if q['isa']==isa];assert len(selected)==2
    ranges[isa]={}
    for pair,rr in rows.items():
        out={}
        for k,times in rr.items():
            signs=[times[h]['direction'] for h in selected];out[k]=dict(percent=sorted(times[h]['percent'] for h in selected),direction=signs[0] if len(set(signs))==1 else 0)
        ranges[isa][pair]=out
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=spec,hosts=hosts,per_isa=ranges),indent=2)+'\n')
