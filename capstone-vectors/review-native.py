from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');spec=rd(p/'source.json');official=rd(p/'pe-inputs.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};rows={};local_domain=[17879040, 5652972]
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
        _,syntax,mode=key.split('/')
        refs=['iced']+(['fast'] if syntax=='intel' and mode!='0' else [])
        pairs=[(ref,t+'/'+api) for ref in refs for t in spec for api in ('capstone','private')]+[(l+'/'+api,t+'/'+api) for l,t in (('base','memory'),('entry','records'),('base','records'),('memory','records')) for api in ('capstone','private')]
        for a,b in pairs:rows.setdefault(a+' -> '+b,{}).setdefault(key,{})[h.name]=compare(data['blocks'],a,b)
    hits=rd(h/'hits.json');assert hits['records']==hits['memory'] and hits['records']['libjpeg-pe32-sse2/1'][2]>0
    domain=rd(h/'packed-domain.json');assert domain==local_domain
    heads=rd(h/'public-records.json');assert len(heads)==9 and len(rd(h/'canonical-rows.json'))==119
    assert rd(h/'riscv-domain.json')['records']==[11352864,2812704,6405120]
    hosts[h.name].update(hits=hits,packed_domain=domain,objects=rd(h/'changed-members.json'))
    for key,info in rd(h/'public-timings.json').items():
        for a,b in (('base','memory'),('entry','records'),('base','records')):
            rows.setdefault(a+' -> '+b,{}).setdefault('controls/'+key,{})[h.name]=compare(info['blocks'],a,b)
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
