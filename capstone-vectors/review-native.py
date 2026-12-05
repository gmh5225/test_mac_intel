from pathlib import Path
import itertools,json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());m=rd(p/'source.json');run=rd(p/'native-run.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};rows={};profs={}
pairs=[('base','options'),('base','reader'),('options','entry'),('reader','entry'),('base','entry')]
for h in sorted((p/'native').iterdir()):
    q=rd(h/'complete.json');clean=rd(h/'cleanup.json')
    assert q['complete'] and q['source']==m and q['rows']==16 and clean['removed']
    isa=q['isa'];assert q['inputs']==rd(p/'pe-inputs.json')
    timing=rd(h/'att-timings.json');profile=rd(h/'profiles.json')
    orig=rd(p/'original-images.json')[isa];layouts=rd(h/'mixed-layouts.json')
    for tag in orig:assert orig[tag]['functions']==layouts[tag]['functions']
    hosts[h.name]=dict(isa=isa,cleanup=clean,original_image_match={s:orig[s]['file']==layouts[s]['file'] for s in orig},images=q['images'])
    slim={key:{tag:v['per_record'] for tag,v in group.items()} for key,group in profile.items()}
    assert slim==profs.setdefault(isa,slim)
    for key,t in timing.items():
        for a,b in pairs:
            signs=[];med=[]
            for suf1,suf2,clock in itertools.product(('','-copy'),('','-copy'),range(2)):
                pct=sorted(100*(row[a+suf1][clock]/row[b+suf2][clock]-1) for row in t['blocks']);assert len(pct)==21
                signs.append(1 if pct[5]>0 else -1 if pct[-6]<0 else 0);med.append(statistics.median(pct))
            rows.setdefault(isa,{}).setdefault(key,{}).setdefault(a+'/'+b,[]).append([signs[0] if len(set(signs))==1 else 0,round(statistics.median(med),3)])
assert len(hosts)==4 and len(rows)==2
for isa,group in rows.items():
    for k,pairs in group.items():
        for key,r in list(pairs.items()):
            assert len(r)==2
            pairs[key]=dict(direction=r[0][0] if r[0][0]==r[1][0] else 0,percent=sorted(t[1] for t in r))
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=m,hosts=hosts,profiles=profs,comparisons=rows),indent=2)+'\n')

