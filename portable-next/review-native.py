from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');ref=rd(p/'reference-records.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};fixed=0;inactive={};enabled=[];tables={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed'];ident=q['host']+'/'+q['profile'];out=hosts.setdefault(ident,{})
    stages=q['results'];assert list(stages)==['base','memory','shift']
    for shape,base in stages['base'].items():
        assert shape not in out and ref[ident][shape]['records']==base['records']
        fixed+=int('fixed' in base['vex']);key=ident+'/'+shape;n=key=='x86_64/clang/mixed-static'
        if n:enabled.append(key)
        deltas={}
        for tag,rows in stages.items():
            b=rows[shape]
            assert b['vex']==base['vex'] and b['records']==base['records']
            assert bool(b['direct'])==(n and tag=='shift')
            if b['direct']:
                tables[tag]=b['table_hash']
                assert list(tables[tag])==(['legacy-packed-memory','i386-lane-memory'] if tag=='shift' else ['legacy-packed-memory'])
            ar=b['darwin'] or b['archive'];old=base['darwin'] or base['archive']
            assert base['signatures'].keys()<=b['signatures'].keys()
            dif=[k for k,v in b['signatures'].items() if base['signatures'].get(k)!=v]
            assert b['indexed']==base['indexed']
            ppc=set(['PPCInstPrinter.c','PPCMapping.c']) if b['indexed'] and tag!='base' else set()
            x86={'X86MemoryFallback32.c','X86I386PackedMemory.c'} if b['direct'] else set()
            if set(dif)!=ppc|x86 or (ar and old!=ar and not (ppc or x86)):
                inactive[key+'/'+tag]=dict(objects=dif,expected=sorted(ppc|x86),archive_changed=old!=ar)
            deltas[tag]=dif
        out[shape]=dict(ppc_indexed=base["indexed"],packed=base['vex'],deltas=deltas,records=base['records'])
assert hosts.keys()==ref.keys() and all(v.keys()==ref[k].keys() for k,v in hosts.items())
assert sum(map(len,hosts.values()))==31 and fixed==20 and enabled==['x86_64/clang/mixed-static']
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,configs=31,fixed=fixed,active=enabled,generators=tables,inactive_differences=inactive,hosts=hosts),indent=2)+'\n')
