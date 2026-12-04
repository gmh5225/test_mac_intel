from pathlib import Path
from collections import Counter,defaultdict
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());run=rd(p/'native-run.json');s=rd(p/'source.json');assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};paired={phase:defaultdict(dict) for phase in ('base/entry','entry/records','base/records')};scores={phase:defaultdict(Counter) for phase in ('base','entry','records')};ratios={phase:defaultdict(dict) for phase in scores}
def compare(blocks,left,right,expected=17):
    bands=[]
    for a in ('','-copy'):
        for b in ('','-copy'):
            for i in (0,1):
                z=sorted(v[left+a][i]/v[right+b][i] for v in blocks);assert len(z)==expected
                bands.append((z[3],statistics.median(z),z[-4]))
    return dict(direction=int(all(t[0]>1 for t in bands))-int(all(t[2]<1 for t in bands)),percent=round(100*(statistics.median(t[1] for t in bands)-1),3))
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');cl=rd(h/'cleanup.json');obs=rd(h/'timings.json')
    assert q['complete'] and q['isa']=='x86_64' and q['source']==s and q['iced']=='8cfc5f57c08fd2e80a4cec9d3d9d36f642b2de31' and q['cases']==len(obs)==62 and cl['removed']
    assert not q['images']['base']['changed']
    for tag in ('entry','records'):
        changed=set(q['images'][tag]['changed'])
        assert {'RISCVDisassembler.c.o','RISCVDisassemblerExtension.c.o'}<=changed<=set(['RISCVDisassembler.c.o','RISCVDisassemblerExtension.c.o','RISCVInstPrinter.c.o'])
        assert rd(h/('reserved-'+tag+'.json'))['status']==0
    assert rd(h/'reserved-base.json')['status']==1
    for stem in ('score','att'):
        f=rd(h/('fixed-path-'+stem+'.json'))['verified'];assert len(f)==6 and all(f[t]==f[t+'-copy'] for t in ('base','entry','records'))
    bios=rd(h/'seabios.json');pe=rd(h/'pe32-panels.json');assert len(pe)==4 and bios['records']>0
    hosts[h.name]=dict(q,cleanup=cl,firmware=bios,pe32=pe)
    pc=rd(h/'public-records.json');pt=rd(h/'public-timings.json');assert len(pc)==9 and len(pt)==39 and all(x['entry']==x['records'] for x in pc.values())
    hosts[h.name]['public_records']=pc
    domain=rd(h/'riscv-domain.json');assert domain['entry']==domain['records'] and domain['entry'][0]>11000000 and domain['entry'][3]==0 and domain['entry'][:3]==domain['unchanged'][:3] and domain['unchanged'][3]==0;hosts[h.name]['riscv_domain']=domain
    disabled=rd(h/'disabled-domain.json')
    assert set(disabled)=={'plain','overlap'} and all(z[0]>11000000 and z[3]==0 for z in disabled.values())
    hosts[h.name]['disabled_domain']=disabled
    for k,row in pt.items():
        for phase,v in paired.items():
            a,b=phase.split('/');v['public/'+k][h.name]=compare(row['blocks'],a,b,19)

    modes=rd(h/'riscv-modes.json');assert len(modes)==15
    for k,row in modes.items():
        for phase,v in paired.items():
            a,b=phase.split('/');v['riscv-mode/'+k][h.name]=compare(row['blocks'],a,b,19)
    hosts[h.name]['vendor_sections']={t:rd(h/('vendor-section-'+t+'.json')) for t in ('base','entry','records')}
    for k,v in obs.items():
        stem,name,mode=k.split('/')
        for engine in ('private','capstone'):
            key='/'.join([stem,engine,name,mode])
            for phase,z in paired.items():
                a,b=phase.split('/');z[key][h.name]=compare(v['blocks'],a+'/'+engine,b+'/'+engine)
            if stem=='att':continue
            for peer in (['iced'] if mode=='0' else ['iced','fast']):
                for phase,sc in scores.items():
                    z=compare(v['blocks'],'records/'+peer,phase+'/'+engine)
                    ratios[phase][key+'/'+peer][h.name]=z
                    sc['/'.join([stem,engine,mode,peer])][{-1:'loss',0:'tie',1:'win'}[z['direction']]]+=1
assert len(hosts)==2 and all(len(v)==178 for v in paired.values())
assert all(sum(v.values())==(26 if k.startswith('score/') else 2) for vs in scores.values() for k,v in vs.items())
rep={phase:{label:sorted(k for k,row in v.items() if all(z['direction']==sg for z in row.values())) for label,sg in [('gains',1),('losses',-1)]} for phase,v in paired.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,run=run,source=s,hosts=hosts,comparisons=paired,ratios=ratios,scores=scores,repeated=rep),indent=2)+'\n')
