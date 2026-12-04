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
    assert not q['images']['base']['changed'] and 'cs.c.o' in q['images']['records']['changed']
    members=[rd(h/('api-members-'+tag+'.json'))['members'] for tag in ('base','entry','records')]
    assert members[0]==members[1]==members[2]
    assert all(q['images'][tag]['changed']==['X86DisassemblerDecoder.c.o','X86Sse64Output.c.o','X86Vex32Output.c.o','cs.c.o'] for tag in ('entry','records'))
    v=rd(h/'option-projection.json');assert v['counts'][0]==196614 and 'routing mismatch' in v['mutation']
    layouts={t:rd(h/('linked-'+t+'.json')) for t in ('base','entry','records')}
    for t in ('entry','records'):
        for name,z in layouts[t].items():
            assert bool(z['reader'])==(name!='api') and (z['optional']==z['generic'])==(name=='api')
    q['link_layouts']=layouts
    opt=rd(h/'split-validation.json');assert opt['entry']==opt['records'] and opt['entry']['records']==28375 and opt['entry']['reentrant_details']
    guard=rd(h/'family-guard.json');assert len(guard)==4 and all(v[0]==10809344+4*2*8*32*256*2 for v in guard.values())
    for stem in ('score','att'):
        f=rd(h/('fixed-path-'+stem+'.json'))['verified'];assert len(f)==6 and all(f[t]==f[t+'-copy'] for t in ('base','entry','records'))
    bios=rd(h/'seabios.json');pe=rd(h/'pe32-panels.json');assert len(pe)==4 and bios['records']>0
    hosts[h.name]=dict(q,cleanup=cl,firmware=bios,pe32=pe)
    pc=rd(h/'public-records.json');pt=rd(h/'public-timings.json');assert len(pc)==9 and len(pt)==39 and all(x['entry']==x['records'] for x in pc.values())
    hosts[h.name]['public_records']=pc
    hosts[h.name]['family_guard']=guard
    domain=rd(h/'riscv-domain.json');assert domain=={'entry':[11352864,2812704,6405120],'records':[11352864,2812704,6405120]};hosts[h.name]['riscv_domain']=domain
    for k,row in pt.items():
        for phase,v in paired.items():
            a,b=phase.split('/');v['public/'+k][h.name]=compare(row['blocks'],a,b,19)

    modes=rd(h/'riscv-modes.json');assert len(modes)==15
    for k,row in modes.items():
        for phase,v in paired.items():
            a,b=phase.split('/');v['riscv-mode/'+k][h.name]=compare(row['blocks'],a,b,19)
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
