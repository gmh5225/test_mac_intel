"""Time the newly verified code spans with the same C and Rust observers as the release."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp,sys
def group(r,w,base,build,lib,ice_lib,flags,save,m):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*args):return sp.check_output(args,text=True)
    def run(*args):sp.run(args,check=True)
    def spans(path):return [tuple(map(int,line.split())) for line in path.read_text().splitlines()]
    def emit(name,rows):
        path=w/(name+'.tsv');path.write_text(''.join('%d %d %d\n'%tuple(v) for v in rows));return path
    spec=m['provenance'];proof=rd(r/'extent-proof.json')
    putty='putty-64-0.85';ssl='libssl3t64-amd64'
    assert proof['released']=='984571ce7b0e7ab3633c912cabe9ba770bec0745' and proof['input_sha256']==spec[putty]['text_sha256'] and proof['iced']==m['iced_revision'] and proof['all_targets_are_instruction_starts']
    assert sha(r/'complete-code.tsv')==proof['new_extent_sha256']
    images=rd(w/'pe-images.json');(w/'pe-images.json').write_text(json.dumps([v for v in images if v['name']==putty]))
    inputs=rd(w/'inputs.json');(w/'inputs.json').write_text(json.dumps({ssl:inputs[ssl]}))
    sys.path.insert(0,str(w));import pe_panels,frozen_deb
    fixtures={name:(f,[tuple(v) for v in z])for name,bits,f,z,info in [*pe_panels.prepare(w),*frozen_deb.prepare(w)]}
    assert set(fixtures)=={putty,ssl} and all(sha(f)==spec[name]['text_sha256'] for name,(f,z)in fixtures.items())
    f,original=fixtures[putty];entry=tuple(proof['function']);prefix=(entry[0],proof['code_bytes'],entry[2])
    pu=spans(r/'complete-code.tsv');assert len(original)==len(pu)==2430 and sorted(pu)==sorted([v for v in original if v!=entry]+[prefix])
    files={'putty64-all':(f,emit('putty64-all',pu)),'putty64-restored':(f,emit('putty64-restored',[prefix]))}
    raw,allssl=fixtures[ssl];assert len(allssl)==spec[ssl]['input_functions']
    special=[tuple(v[:3])for v in spec[ssl]['excluded_incompatible_extents']];assert len(special)==6 and set(special)<=set(allssl)
    files['openssl-ifma']=(raw,emit('openssl-ifma',special))
    all_path=emit('openssl-all',allssl);pre=w/'runner';fixed=w/'corrected'
    def check(exe,f,path):
        lines=get(exe,'audit','0','1',f,path,'64').splitlines()
        v=[tuple(map(int,b.split()))for b in lines]
        assert [b[:3] for b in v]==spans(path)
        return v
    def exact(v):return all(b[3]==b[4] and b[1]==b[5] for b in v)
    pucheck=check(pre,*files['putty64-all']);assert exact(pucheck)
    dropped=check(pre,*files['openssl-ifma']);assert [list(v)for v in dropped]==spec[ssl]['excluded_incompatible_extents']
    fix=rd(r/'ifma.json');patch=r/'ifma.patch';assert fix['parent']==m['checkout_commit'] and sha(patch)==fix['sha256']
    run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree').strip()==fix['tree']
    run('cmake','--build',build,'--parallel','4','--target','capstone_static')
    run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',fixed)
    run('clang++','-O2','-I',base/'include',w/'vectors.cpp',lib,'-o',w/'fixed-vectors')
    sslcheck=check(fixed,raw,all_path);assert exact(sslcheck) and check(fixed,*files['putty64-all'])==pucheck
    new=check(fixed,*files['openssl-ifma']);assert exact(new) and sum(v[4]for v in new)==3277
    vectors=[tuple(map(int,a.split()))for a in get(w/'fixed-vectors','64',raw,all_path).splitlines()]
    assert len(vectors)==len(allssl)
    simd=[v for v,(count,vec) in zip(allssl,vectors) if vec>=8 and vec>=.15*count]
    old=emit('ssl-frozen',[v for v in simd if v not in special]);assert sha(old)==spec[ssl]['extent_sha256']
    files['openssl-all-simd']=(raw,emit('openssl-all-simd',simd))
    assert set(special)<=set(simd)
    def attempts(lines):return sum(v[4]for v in lines)
    audit=dict(putty_functions=len(pu),putty_attempts=attempts(pucheck),restored_instructions=proof['instructions'],putty_data_bytes=proof['table_bytes'],openssl_functions=len(sslcheck),openssl_simd=len(simd),openssl_all_attempts=attempts(sslcheck),original_disagreements=dropped,repaired_rows=new,records={k:dict(functions=len(spans(s)),bytes=sum(v[1]for v in spans(s)),index=sha(s))for k,(f,s)in files.items()})
    mem=rd(r/'memory.json');patch=r/'memory.patch'
    assert mem['parent']==fix['commit'] and sha(patch)==mem['sha256']
    run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree').strip()==mem['tree']
    run('cmake','--build',build,'--parallel','4','--target','capstone_static')
    writer=w/'writer';run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',writer)
    assert check(writer,raw,all_path)==sslcheck and check(writer,*files['putty64-all'])==pucheck
    assert check(writer,*files['openssl-ifma'])==new
    save('audit',audit);timings={}
    affinity=['setarch',platform.machine(),'-R'];copies=('a','b');stages={'corrected':fixed,'memory':writer}
    for label,(f,path) in files.items():
        for mode in range(3):
            for stage,exe in stages.items():
                key=f'{stage}/{label}/{mode}';engines=('capstone','private','iced')if mode==0 else ('capstone','private','iced','fast')
                def visit(engine,n):return list(map(int,get(*affinity,exe,engine,str(mode),str(n),f,path,'64').split()))
                warm={t:visit(t,1)for t in engines};assert all(v[2:5]==warm['iced'][2:5] for v in warm.values())
                if label in ('openssl-ifma','putty64-restored'):assert warm['iced'][2:4]==[3277 if label=='openssl-ifma' else 2916,0]
                n=max(1,math.ceil(5e6/min(v[0] for v in warm.values())));digests={t:visit(t,n)[2:]for t in engines}
                tags=[(t,c)for t in engines for c in copies];rng=random.Random(key);blocks=[]
                for _ in range(17):
                    rng.shuffle(tags);block={}
                    for t,c in tags+tags[::-1]:
                        sample=visit(t,n);assert sample[2:]==digests[t] and min(sample[:2])>0
                        v=block.setdefault(t+'/'+c,[0,0]);v[0]+=sample[0];v[1]+=sample[1]
                    blocks.append(block)
                timings[key]=dict(reps=n,warm=warm,cycles=blocks);save('timings',timings)
    assert len(timings)==24
    save('complete',dict(complete=True,checkout=m['checkout_commit'],corrected=fix,memory=mem,neverd=m['neverd'],iced=m['iced_revision'],isa=platform.machine(),cpu=get('lscpu'),images={s:sha(exe)for s,exe in stages.items()},rows=len(timings)))

