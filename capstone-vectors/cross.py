"""Compare exact binaries at fixed rotating inodes on the same ranges."""
from hashlib import sha256
from pathlib import Path
import math,random,os,json,subprocess as sp
def cross(r,w,selected,links,save,get):
    policy=json.loads((r/'cross.json').read_text())
    for route in policy['keys']:
        prev=links['parent'][route]
        cur=links['prior'][route]
        assert prev['sha']==policy['sha']['parent'][route] and links['base'][route]['sha']==policy['sha']['base'][route]
        extra='.cs_x86_pe32_vex_register'
        assert set(cur['sections'])==set(prev['sections'])|{extra}
        assert cur['sections'][extra][1]==19 and extra not in prev['sections']
        assert all(v[:2]==cur['sections'][k][:2]for k,v in prev['sections'].items())
        assert set(cur['symbols'])==set(prev['symbols'])
        assert [k for k,v in cur['symbols'].items()if v!=prev['symbols'][k]]==['tryOutput32']
        old,new=[v['symbols']['tryOutput32'][0]for v in (prev,cur)]
        assert old[:2]==new[:2] and old[1]==2292
        changed=[k for k,v in prev['sections'].items()if v!=cur['sections'][k]]
        assert '.cs_x86_i386_text'in changed and not set(changed)-{'.cs_x86_i386_text','.eh_frame','.eh_frame_hdr','.note.gnu.build-id','.gcc_except_table'},changed
        from elftools.elf.elffile import ELFFile
        captures=[]
        for t0,sym in (('parent','X86_writeVectorOutput'),('prior','X86_writeAdmittedVector32')):
            with (w/(route+'-'+t0)).open('rb')as stream:
                elf=ELFFile(stream);tab=elf.get_section_by_name('.symtab')
                dest,=tab.get_symbol_by_name(sym)
                sec=elf.get_section_by_name('.cs_x86_i386_text');off=old[0]-sec['sh_addr']+1552
                raw=sec.data();assert raw[off-1]==0xe8
                target=old[0]+1556+int.from_bytes(raw[off:off+4],'little',signed=True)
                assert target==dest['st_value']
                if t0=='prior':
                    assert dest['st_size']==19 and target==cur['sections'][extra][0]
                    tail=elf.get_section_by_name(extra).data()
                    assert tail[14]==0xe9
                    writer,=tab.get_symbol_by_name('writeVexRegisterOutput')
                    assert target+19+int.from_bytes(tail[15:19],'little',signed=True)==writer['st_value']
                captures.append(raw[:off]+raw[off+4:])
        assert captures[0]==captures[1]
        entry=links['entry'][route]
        assert entry['symbols']==cur['symbols']
        a,b=cur['sections'],entry['sections']
        extra='.cs_x86_att64_prepared'
        assert set(b)==set(a)|{extra} and b[extra][1]==210
        assert all(v[:2]==b[k][:2]for k,v in a.items())
        changed={k for k in a if a[k]!=b[k]}
        sec='.cs_x86_public_iter_text'
        assert sec in changed and changed<={sec,'.eh_frame','.eh_frame_hdr','.note.gnu.build-id','.gcc_except_table'},changed
        captures=[]
        for tag,sym in [('prior','X86_disasmIterATT64'),('entry','X86_disasmIterATTPrepared64')]:
            with (w/(route+'-'+tag)).open('rb')as stream:
                elf=ELFFile(stream);text=elf.get_section_by_name(sec);tab=elf.get_section_by_name('.symtab')
                selector,=tab.get_symbol_by_name('cs_select_public_iter')
                dest,=tab.get_symbol_by_name(sym)
                addr=selector['st_value']-text['sh_addr']+102;raw=text.data()
                assert selector['st_size']==187 and raw[addr-3:addr].hex()=='488d15'
                assert text['sh_addr']+addr+4+int.from_bytes(raw[addr:addr+4],'little',signed=True)==dest['st_value']
                if tag=='entry':
                    assert [dest['st_value'],dest['st_size']]==b[extra][:2]
                    assert tab.get_symbol_by_name('X86_disasmIterATT64')
                captures.append(raw[:addr]+raw[addr+4:])
        assert captures[0]==captures[1]
    policy['sha']['entry']={route:links['entry'][route]['sha'] for route in policy['keys']}
    assert all(links['prior'][r0]['sha']==policy['sha']['prior'][r0]for r0 in policy['keys'])
    assert policy['sha']['iced']=={r0:sha256((w/'gas').read_bytes()).hexdigest()for r0 in policy['keys']}
    labels=policy['labels']
    alloc=json.loads((Path(os.environ['RUNNER_TEMP'])/'allocation.json').read_text())
    assert alloc['fitted']
    core=list(os.sched_getaffinity(0));assert len(core)==1
    slots=[w/('cross-'+str(i))for i in range(10)]
    for slot in slots:slot.touch(mode=0o700)
    inodes=[s.stat().st_ino for s in slots];assert len(set(inodes))==10
    active=w/'fixed-client'
    trial=dict(policy=policy,ino=inodes,core=core,seed=os.environ['GITHUB_RUN_ID']+':'+os.environ['RUNNER_NAME'],routes={})
    for route,keys in policy['keys'].items():
        rec=trial['routes'][route]=dict(cases={},epochs=[])
        data=[(w/('gas' if tag=='iced' else route+'-'+tag)).read_bytes()for tag in labels]
        dig=[sha256(v).hexdigest()for v in data]
        assert [links[t][route]['sha']for t in labels[:-2]]==dig[:-2] and dig==[policy['sha'][t][route]for t in labels]
        assert len(set(dig))==5
        rec['sha']=dig
        def install(seq):
            active.unlink(missing_ok=True)
            for path,inode,i in zip(slots,inodes,seq):
                path.write_bytes(data[i])
                assert path.stat().st_ino==inode and sha256(path.read_bytes()).hexdigest()==dig[i]
        def play(key,i,n):
            src,engine,m=key.split('/')
            buf,ix,bits=selected[src]
            if i>=8:engine='fast' if route=='intel'else 'gas'
            q=slots[seq.index(i)]
            active.unlink(missing_ok=True)
            os.link(q,active)
            assert os.path.samefile(active,q)
            row=list(map(int,get('setarch','x86_64','-R',active,engine,m,str(n),buf,ix,bits).split()))
            assert len(row)==6 and min(row[:2])>0
            return row
        rng=random.Random(trial['seed']+':'+route)
        seq=list(range(10));install(seq)
        for key,one in keys.items():
            warm=[play(key,j,1)for j in range(len(labels))]
            assert all(val[2:]==one for val in warm[:-2]) and warm[-1][2:]==warm[-2][2:]==policy['iced'][route][key]
            n=max(1,math.ceil(policy['ms']*1e6/min(val[0] for val in warm)))
            truth=play(key,0,n)[2:]
            assert truth[:2]==[v*n for v in one[:2]] and truth[3]==one[3]*n%2**64
            ic=play(key,8,n)[2:];assert ic[:3]==truth[:3] and ic[3]==warm[-1][-1]*n%2**64
            rec['cases'][key]=dict(reps=n,warm=warm,truth=truth,ice=ic,blocks=[])
        for rnd in range(policy['blocks']//10):
            perm=list(range(10));rng.shuffle(perm)
            shifts=list(range(10));rng.shuffle(shifts)
            for k in shifts:
                seq=perm[k:]+perm[:k];install(seq)
                order=list(keys);rng.shuffle(order)
                rec['epochs'].append([seq,order])
                for key in order:
                    case=rec['cases'][key]
                    ids=list(range(len(labels)));rng.shuffle(ids)
                    times=[]
                    for j in ids+ids[::-1]:
                        row=play(key,j,case['reps'])
                        assert row[2:]==case['ice' if j>=8 else 'truth']
                        times.append(row[:2])
                    case['blocks'].append([ids,times])
        save('cross',trial)
    if os.environ['GITHUB_RUN_ID'] and alloc['slot']==1:
        from cost import profile
        opts=['valgrind','--quiet','--tool=callgrind','--dump-instr=yes','--dump-line=no','--compress-pos=no','--compress-strings=no',
              '--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(w/'epoch'),'--log-file='+str(w/'vg.log')]
        work={}
        route='att';engine='capstone'
        for src,mode in [('putty-32-0.85','1'),('jpeg-avx2-i386','1'),('libmvec-amd64','1'),('libmvec-amd64','2')]:
            buf,ix,bits=selected[src]
            key=src+'/'+engine+'/'+mode
            for tag in ('parent','prior','entry'):
                exe=w/(route+'-'+tag)
                assert sha256(exe.read_bytes()).hexdigest()==policy['sha'][tag][route]
                runs=work[key+'/'+tag]=[]
                for n in (1,2):
                    def invoke(*flags):
                        return list(map(int,get('setarch','x86_64','-R',*flags,exe,engine,mode,str(n),buf,ix,bits).split()))[2:]
                    v=invoke(*opts);assert v==invoke()
                    if n==1:assert v==policy['keys'][route][key]
                    z=profile(w/'epoch')
                    runs.append(dict(n=n,value=v,events=z['events'],totals=z['totals'],exclusive=z['exclusive'],calls=z['calls']))
                    (w/'epoch').unlink()
                    (w/'vg.log').unlink(missing_ok=True)
                save('work',work)
