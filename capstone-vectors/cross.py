"""Compare exact binaries at fixed rotating inodes on the same ranges."""
from hashlib import sha256
from pathlib import Path
import math,random,os,json,subprocess as sp
def cross(r,w,selected,links,save,get):
    policy=json.loads((r/'cross.json').read_text())
    assert all(links[tag][k]['sha']==policy['sha'][tag][k] for tag in ('base','parent','prior') for k in ('intel','att'))
    policy['sha']['entry']={route:links['entry'][route]['sha'] for route in policy['keys']}
    assert all(links['prior'][r0]['sha']==policy['sha']['prior'][r0]for r0 in policy['keys'])
    assert policy['sha']['iced']=={r0:sha256((w/'gas').read_bytes()).hexdigest()for r0 in policy['keys']}
    for rt in ('intel','att'):
        a,b=[links[k][rt]['sections']for k in ('prior','entry')]
        assert set(a)==set(b)and all(a[k][:2]==b[k][:2]for k in a)
        delta={k for k in a if a[k]!=b[k]}
        assert '.cs_x86_att_legacy32' in delta and not delta-{'.cs_x86_att_legacy32','.eh_frame','.eh_frame_hdr','.note.gnu.build-id'},delta
        left,right=[links[k][rt]['symbols']for k in ('prior','entry')]
        assert set(left)==set(right)and {k for k in left if left[k]!=right[k]}=={'X86_writeATT32Legacy'}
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
        from elftools.elf.elffile import ELFFile
        versions={}
        for tag in ('base','parent','prior','entry'):
            path=w/(route+'-'+tag)
            with path.open('rb')as stream:
                elf=ELFFile(stream);tab=elf.get_section_by_name('.symtab');records={}
                for sym in tab.iter_symbols():
                    if sym['st_info']['type']!='STT_FUNC' or not sym['st_size'] or not isinstance(sym['st_shndx'],int):continue
                    sec=elf.get_section(sym['st_shndx'])
                    pc=sym['st_value'];size=sym['st_size'];start=pc-sec['sh_addr']
                    assert 0<=start and start+size<=sec['sh_size']
                    stream.seek(sec['sh_offset']+start);body=stream.read(size)
                    records.setdefault(sym.name,[]).append([pc,size,sec.name,sha256(body).hexdigest()])
                versions[tag]=records
            dis=get('objdump','-dw','--disassemble=X86_writeATT32Legacy',path)
            assert '<X86_writeATT32Legacy>:'in dis
            save('record-'+tag,dis)
        save('functions',versions)
        for src,mode in [('openblas-i386-nehalem','1'),('openblas-i386-nehalem','2'),('openblas-i386-core2','1'),('jpeg-avx2-i386','1')]:
            buf,ix,bits=selected[src]
            key=src+'/'+engine+'/'+mode
            for tag in ('base','parent','prior','entry'):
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
