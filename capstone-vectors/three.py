from pathlib import Path
from collections import defaultdict
import hashlib,io,json,math,os,platform,random,statistics,struct,subprocess as sp,zipfile

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    digest=lambda raw:hashlib.sha256(raw).hexdigest()
    rd=lambda path:json.loads(path.read_bytes())
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    spec=rd(r/'source.json');known=rd(r/'known-images.json');ref=rd(r/'extensions.json');domain=rd(r/'verified-domains.json')
    blob=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url']]);assert digest(blob)==ref['package']
    inputs={}
    with zipfile.ZipFile(io.BytesIO(blob)) as f:
        for name,s in ref['modules'].items():
            raw=f.read(name);pe=struct.unpack_from('<I',raw,60)[0];n=struct.unpack_from('<H',raw,pe+6)[0];a=pe+24+struct.unpack_from('<H',raw,pe+20)[0]
            sec,=[i for i in range(a,a+40*n,40) if raw[i:i+8].rstrip(b'\0')==b'.text']
            size,rva,_,pos=struct.unpack_from('<IIII',raw,sec+8);body=raw[pos:pos+size]
            assert digest(raw)==s['file_sha256'] and digest(body)==s['text_sha256'] and len(body)==s['bytes']
            data=w/(name+'.bin');data.write_bytes(body);inputs[name]=(data,s['base'])
    imgs={};rows={};windows={};isa=platform.machine()
    for tag in spec:
        if tag!='base':
            f=r/(tag+'.patch');assert digest(f.read_bytes())==spec[tag]['sha256'];run('git','-C',base,'apply','--index',f);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==spec[tag]['tree']
        exe=w/('score-'+tag);run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe)
        imgs[tag]=dict(archive=digest(lib.read_bytes()),score=digest(exe.read_bytes()))
        assert all(v==known['base' if tag=='base' else 'entry'][k] for k,v in imgs[tag].items());save('images',imgs)
        unmodified=imgs[tag]['archive'];source=base/'cs.c';old=source.read_bytes();anchor=b'MCInst_InitX86(&mci);';assert old.count(anchor)==1
        try:
            source.write_bytes(old.replace(anchor,b'extern unsigned long long full_records; ++full_records; '+anchor))
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            prog=w/'census';run('clang++','-std=c++17','-O2','-I',base/'include',r/'census.cpp',lib,'-lm','-o',prog)
            for name,(data,addr) in inputs.items():
                expected=domain[name]['fixed/public'];expected=[expected['equal_bytes'],expected['accepted'],expected['rejected']]
                for mode in (1,2):
                    key=name+'/'+str(mode);h={};ws=[];tot=None
                    for line in get(prog,data,str(addr),str(mode)).splitlines():
                        if line.startswith('T '):tot=list(map(int,line[2:].split()))
                        elif line.startswith('W '):ws.append(tuple(map(int,line[2:].split())))
                        else:
                            kind,direct,full,word,bucket=line.split(' ',4);assert kind=='R';h[bucket]=[int(direct),int(full),word]
                    assert tot==expected and sum(z[0]+z[1] for z in h.values())==tot[1]
                    rows.setdefault(tag,{})[key]=dict(total=tot,histogram=h)
                    if tag=='scoped' and mode==1:windows[name]=ws
            save('counts-'+tag,rows[tag])
        finally:
            run('git','-C',base,'checkout-index','--force','--index','--','cs.c')
            assert source.read_bytes()==old
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            assert digest(lib.read_bytes())==unmodified
    for k,v in rows['base'].items():
        old=v['histogram'];new=rows['scoped'][k]['histogram'];assert old.keys()==new.keys()
        for key,(direct,full,_) in old.items():
            assert sum(new[key][:2])==direct+full and new[key][1]<=full
            if new[key][1]<full:assert key.split('|')[1].startswith('0f'),(k,key)
    selected={};timings={};exe=w/'score-scoped';os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for name in ('_decimal.pyd','python312.dll','sqlite3.dll'):
        data,addr=inputs[name];bins=defaultdict(list)
        for row in windows[name]:bins[(row[1]//32,row[3]//8,row[4]//8)].append(row)
        pairs=[]
        for binrows in bins.values():
            ordered=sorted(binrows,key=lambda z:(z[2],z[0]))
            for i in range(len(ordered)//2):
                a,b=ordered[i],ordered[-1-i]
                if b[2]>a[2]:pairs.append((a,b))
        pairs.sort(key=lambda q:(-(q[1][2]-q[0][2]),q[0][0]));pairs=pairs[:32];assert len(pairs)>=8,(name,len(pairs))
        selected[name]=dict(pairs=pairs,columns=['offset','bytes','full','memory','control_transfer'],instructions=128*len(pairs))
        for side,kind in enumerate(('low','high')):
            idx=w/(name+'-'+kind+'.tsv');idx.write_text(''.join('%d %d %d\n'%(a[0],a[1],addr+a[0]) for a in sorted(q[side] for q in pairs)))
            for mode in (1,2):
                def pick(eng,n):return list(map(int,get('setarch',isa,'-R',exe,eng,str(mode),str(n),data,idx,'32').split()))
                first={eng:pick(eng,1) for eng in ('private','fast')};assert first['private'][2:5]==first['fast'][2:5] and first['private'][2:4]==[128*len(pairs),0]
                reps=max(1,math.ceil(5e6/min(v[0] for v in first.values())));expected={eng:pick(eng,reps)[2:] for eng in first}
                sequence=list(first);blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+name+kind+str(mode))
                for _ in range(19):
                    rng.shuffle(sequence);obs={eng:[0,0] for eng in sequence}
                    for eng in sequence+sequence[::-1]:
                        val=pick(eng,reps);assert val[2:]==expected[eng] and min(val[:2])>0
                        for i in (0,1):obs[eng][i]+=val[i]
                    blocks.append(obs)
                timings['/'.join((name,kind,str(mode)))]=dict(reps=reps,instructions=128*len(pairs),blocks=blocks)
    save('windows',selected);save('timings',timings);save('cpu-model',json.loads(get('lscpu','-J')))
    assert len(rows['scoped'])==22 and len(timings)==12
    save('complete',dict(complete=True,source=spec,images=imgs,iced=m['iced_revision'],modules=len(inputs)))
