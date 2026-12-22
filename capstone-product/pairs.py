"""GUI: process creation -> first usable flush; regular disassembly navigation -> paint."""
from gui import *
import gui
import platform,random,bench
def run():
    rounds=int(sys.argv[1]) if len(sys.argv)>1 else 6
    assert rounds>=2 and not rounds%2
    sides=['original','entry']
    names=['avcodec-pe32','putty-pe32','putty-amd64','libmvec-amd64','arm64-ls','arm-ls','ppc64el-ls','mips64el-ls','riscv64-ls']
    tasks=[('startup',n) for n in names]+[('interaction',n)for n in names[1:]]
    labels=['original','entry','entry-copy','original-copy']
    seed=12718
    rng=random.Random(seed)
    cases=set(os.environ.get('CASES','').split(','))
    if '' not in cases:tasks=[(m,n)for m,n in tasks if n in cases]
    assert tasks
    status=dict(count=rounds,seed=seed,profile=os.getenv('PROBE_PROFILE','default'),images={n:v['binary'] for n,v in data.items()},machine=platform.machine(),cores=os.cpu_count(),threads=os.getenv('NEVERD_THREADS','auto'))
    save(out/'design.json',status)
    execution=[]
    errors=[]
    seen={}
    launches=[]
    def one(m,n,tag,b):
        label=m+'-'+n
        a=tmp/tag.split('-')[0]
        before=os.getloadavg()
        v=launch(a,n,m,tag=label+'-'+tag if b<0 else None,timeout=300)
        v['load']=before
        if m=='interaction':
            assert sorted(v['phases'])==['jump_cold','jump_warm']
            identity=[v['count']]+[v['phases'][k]['identity'] for k in ('jump_cold','jump_warm')]
        else:
            assert -2 < v['entry_delay'] and v['launch']<v['wall']+2, v
            identity=v['identity']
        # Match each complete RISC-V launch against the two real
        # 18-row worker states once both controls have run below.
        if label=='startup-riscv64-ls':
            assert v['loaded']==18
            seen.setdefault(label,identity)
            launches.append((b,tag,v['identity'],v['full']))
        elif seen.setdefault(label,identity)!=identity:
            errors.append([b,label,tag,seen[label],identity])
            save(out/'different.json',errors)
        return v
    for m,n in tasks:
        print('checking',m,n,flush=True)
        if m=='startup':
            records=[]
            for k in sides:
                v=launch(tmp/k,n,m,tag='preflight-'+n+'-'+k,timeout=300)
                records.append(v['loaded'])
            # Compare the complete first page, not a concurrently appended
            # full continuation. Keep the complete report and raw hash too.
            gui.first_rows[n]=min(records)
            save(out/'page-lengths.json',gui.first_rows)
        for k in sides:one(m,n,k,-1)
    save(out/'identities.json',seen)
    for j in range(rounds):
        if j%2==0:rng.shuffle(tasks)
        batch={}
        for t,(m,n) in enumerate(tasks):
            v={}
            a,b=sides if (t+j)%2==0 else sides[::-1]
            for tag in (a,b,b+"-copy",a+"-copy"):
                v[tag]=one(m,n,tag,j)
            batch[m+'/'+n]=v
            print(j,m,n,*(round(t['launch'] if m=='startup' else sum(t['phases']['jump_cold']['times']))for t in v.values()),flush=True)
        execution.append(batch)
        save(out/'gui-pairs.json',execution)
    if os.getenv('SKIP_PAGES')!='1':
        paths={k:tmp/s/('libneverd.so' if linux else 'libneverd.dylib') for k,s in zip(['base','entry'],sides)}
        summary=bench.paired(out,paths,tmp/'inputs','pages',max(8,rounds),False)
        save(out/'page-summary.json',summary)
        rec=json.loads((out/'pagesbase-verify.json').read_bytes())['records']
        for side,path in paths.items():
            rr=json.loads(sp.check_output([sys.executable,root/'compare.py',path,tmp/'inputs','pagesverify'],env=dict(os.environ,NEVERD_THREADS='1')))
            save(out/(side+'-one-thread.json'),rr)
            assert rr['records']==rec, (side,[k for k in rec if rr['records'][k]!=rec[k]])
    # An independent process for every cold jump. Keep it out of the 24
    # standard samples, so no measured destination can warm another.
    os.environ["ND_DIRECT_PROBE"]="1"
    direct=[]
    for j in range(6):
        a,b=sides if j%2==0 else sides[::-1]
        block={}
        for tag in (a,b,b+"-copy",a+"-copy"):
            v=launch(tmp/tag.split('-')[0],'putty-amd64','interaction',tag='direct-'+tag if not j else None,timeout=300)
            z=v['phases']
            assert len(z['jump_cold']['times'])==len(z['jump_warm']['times'])==1
            sig=[z[k]['identity']for k in ('jump_cold','jump_warm')]
            if not direct and not block:expected=sig
            assert sig==expected
            block[tag]=v
        direct.append(block)
        save(out/'direct.json',direct)
    # The last line of the initial 18-row RISC-V page names a .plt stub.
    # Check each discovery state in a clean process, separately from timing.
    sys.path.insert(0,str(nw/'tools/neverd-worker/tests'))
    from transport_test import Client
    sides1={}
    for stage in ('original','entry'):
        states={}
        for ready in (False,True):
            with Client(str(tmp/stage/'neverd-worker'))as c:
                def request(op,args):
                    r=c.call(op,args,timeout=300)
                    assert r['status']=='ok',str(r)[:120]
                    return r['payload']
                request('open',dict(path=str(tmp/'inputs/riscv64-ls.elf'),warm=False,analysis=True,step_discovery=True,read_only=True,prepare_views=False))
                if ready:
                    msg=c.next(lambda x:x.get('type')=='heartbeat'and (x.get('background')or{}).get('state')in('ready','unavailable'),timeout=300)
                    assert msg['background']['state']=='ready'
                view=request('listing',dict(address='0x5b4c',sub=0,before=0,after=18,complete_anchor_item=True,recover_address='0x5b4c',if_none_match=''))
                states[str(ready)]=view['lines']
        sides1[stage]=states
        save(out/'riscv-states.json',sides1)
    assert sides1['original']==sides1['entry']
    for state,name in [('False','unk_3C00'),('True','___libc_start_main')]:
        tail=sides1['entry'][state][-1]
        assert tail['target']=='0x3c00' and tail['text'].endswith(name),tail
    template=json.loads((out/'startup-riscv64-ls-original.json').read_bytes())['listing']
    canonical={}
    for state,lines in sides1['original'].items():
        assert len(lines)==18
        text=[v['prefix']+' '+v['text']for v in lines]
        canonical[digest(dict(template,loaded_text=text)),digest(dict(template,loaded_text='\n'.join(text)))]=state
    assert len(canonical)==2 and len(launches)==2+4*rounds
    save(out/'verified-states.json',[(b,k,a,h,canonical[a,h])for b,k,a,h in launches])
    full={}
    for stage in sides:
        lib=tmp/stage/'libneverd.so'
        for mode in ('auto','one'):
            env=dict(os.environ)
            if mode=='one':env['NEVERD_THREADS']='1'
            else:env.pop('NEVERD_THREADS',None)
            values=json.loads(sp.check_output([sys.executable,root/'compare.py',lib,tmp/'inputs','full'],env=env))
            full[stage+'-'+mode]=values
            save(out/'full-functions.json',full)
            assert full['original-auto']==values,(stage,mode)
    save(out/'gui-complete.json' ,dict(pairs=rounds,requests=len(execution)*len(tasks)*4,errors=len(errors)))
    assert not errors,errors[:2]
if __name__=='__main__':run()
