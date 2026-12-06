from pathlib import Path
import hashlib,json,subprocess as sp
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');ref=rd(p/'reference-records.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};fixed=0;inactive={};enabled=[];tables={}
repo=next(p.parent.glob('round579-*'))/'source';raw_hashes={};blobs={tag:sp.check_output(['git','-C',repo,'show',node['commit']+':arch/X86/X86GenOpcodeAccess.inc']) for tag,node in s['stages'].items() if tag!='base'}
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
            assert bool(b['direct'])==(n and tag!='base')
            if b['table_hash']:
                assert tag!='base' and shape.split('-')[1]=='static' and q['profile'] not in ('reduced','diet')
                blob=blobs[tag];assert b'\r' not in blob
                platform_bytes=blob.replace(b'\n',b'\r\n') if 'windows-2022' in h.name else blob
                raw_hashes[key+'/'+tag]=b['table_hash']['canonical'];assert hashlib.sha256(platform_bytes).hexdigest()==raw_hashes[key+'/'+tag]
                tables[key+'/'+tag]=hashlib.sha256(blob).hexdigest()
            elif tag!='base':
                assert q['profile'] in ('reduced','diet') or shape.split('-')[1]!='static'
            ar=b['darwin'] or b['archive'];old=base['darwin'] or base['archive']
            assert base['signatures'].keys()<=b['signatures'].keys()
            dif=[k for k,v in b['signatures'].items() if base['signatures'].get(k)!=v]
            if b['direct']:
                assert set(dif)==({'X86ATTInstPrinter.c','X86IntelInstPrinter.c','X86Mapping.c'} if tag=='memory' else {'X86ATTInstPrinter.c','X86IntelInstPrinter.c','X86PrinterAccess.c'}),(key,dif)
            elif dif or (ar and old!=ar):
                inactive[key+'/'+tag]=dict(objects=dif,archive_changed=old!=ar)
            deltas[tag]=dif
        out[shape]=dict(packed=base['vex'],deltas=deltas,records=base['records'])
assert hosts.keys()==ref.keys() and all(v.keys()==ref[k].keys() for k,v in hosts.items())
assert sum(map(len,hosts.values()))==31 and fixed==20 and enabled==['x86_64/clang/mixed-static']
assert all(len({v for t,v in tables.items() if t.endswith('/'+tag)})==1 for tag in ('memory','shift')) and len(set(tables.values()))==1
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,configs=31,fixed=fixed,active=enabled,generators=tables,checked_out_hashes=raw_hashes,inactive_differences=inactive,hosts=hosts),indent=2)+'\n')
