from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());r=rd(p/'native-run.json');s=rd(p/'source.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};cmp={};stages=list(s['variants']);groups=[('base','isolated')]
def compare(blocks,old,new):
    vals=[];sign=[]
    for i in (0,1):
        for a in ('','-copy'):
            for b in ('','-copy'):
                z=sorted(100*(q[old+a][i]/q[new+b][i]-1) for q in blocks);assert len(z)==15
                vals.append(statistics.median(z));sign.append(1 if z[3]>0 else -1 if z[-4]<0 else 0)
    return dict(percent=round(statistics.median(vals),3),direction=sign[0] if len(set(sign))==1 else 0,medians=vals)
for h in sorted((p/'native').iterdir()):
    q=rd(h/'complete.json');log=rd(h/'source.json');clean=rd(h/'cleanup.json');records=rd(h/'records.json');inputs=rd(h/'inputs.json')
    assert q['complete'] and q['source']==s and q['llvm']==log['llvm']==log['llvm_main_at_start'] and not log['prebuilt'] and clean['removed']
    assert len({k.split('/')[1] for k in rd(h/'timings.json') if k.startswith('public/')})==11
    assert set(records)==set(stages) and rd(h/'windows-simd.json')==rd(p/'pe-inputs.json')
    assert q['samples']==len(inputs)==30 and q['records']==len(records['base'])==129 and q['tests']>=43 and all(records[k]==records['base'] for k in stages)
    assert q['isa'] in ('aarch64','x86_64') and all(len(t)==int(q['isa']=='aarch64') for t in q['skipped'].values())
    im=q['images'];assert im['base']['changed']==[]
    expected=rd(p/'expected-objects.json')[q['isa']]
    if q['isa']=='x86_64':assert im['isolated']['changed']==['X86Vex32Output.c.o']
    assert list(im)==list(expected) and all(set(expected[tag])<=set(im[tag]['changed']) for tag in expected)
    assert all(rd(h/('cache-'+t+'.json'))==rd(p/'transition-oracle.json') for t in stages)
    if q['isa']=='x86_64':
        families=('vector_fallback64','plain_evex','vex3_memory')
        alien={'.cs_x86_'+kind+'_'+section for kind in families for section in ('text','rodata')}
        for tag in stages:
            sections=rd(h/('layout-reference-'+tag+'.json'))['sections']
            assert not (set(sections)&alien),(h,tag,set(sections)&alien)
    q['layout_proof']=rd(h/'layout-proof.json');q['cpu']=rd(h/'cpu.json')
    if q['isa']=='x86_64':
        for layout in q['layout_proof'].values():
            assert '.cs_x86_att_alu' in layout['changed']
            assert '.text' not in layout['moved'] and '.rodata' not in layout['moved']
            assert all(0 <= f['load_end'][1]-f['load_end'][0] <= 4096 for f in q['layout_proof'].values())
    else:
        assert all(f['exact'] for f in q['layout_proof'].values())
    assert all(inputs[name]==ref['text_sha256'] for name,ref in rd(p/'arm-kernels.json')['kernels'].items())
    assert all(inputs[name]==ref['text'] for name,ref in rd(p/'ppc-inputs.json').items())
    hosts[h.name]=dict(q,inputs=inputs,records_checked=records['base'],cleanup=clean)
    if q['isa'] in ('x86_64','aarch64'):
        tt=rd(h/'timings.json');assert len(tt)==q['timed']==121
        fp=rd(h/'fixed-path-product.json');assert len(fp['verified'])==2*len(stages)
        assert len(rd(h/'fixed-path-reference.json')['verified'])==2*len(stages)
        for a,b in groups:
            record=cmp.setdefault(a+'/'+b,{})
            for k,z in tt.items():record.setdefault(k,{})[h.name]=compare(z['blocks'],a,b)
assert len(hosts)==2 and next(iter(hosts.values()))['isa']=='x86_64'
x=next(iter(hosts.values()));assert all(v['records_checked']==x['records_checked'] and v['inputs']==x['inputs'] for v in hosts.values())
repeated={s:{t:[k for k,hs in rows.items() if all(z['direction']==dir for z in hs.values())] for t,dir in (('gains',1),('losses',-1))} for s,rows in cmp.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,overall_goal_complete=False,source=s,run=r,hosts=hosts,comparisons=cmp,repeated=repeated),indent=2)+'\n')
