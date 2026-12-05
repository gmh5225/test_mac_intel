from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
import hashlib,io,json,math,os,platform,random,shutil,struct,subprocess as sp,zipfile
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda raw:hashlib.sha256(raw).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    s=json.loads((r/'source.json').read_bytes());imgs={};layouts={}
    def sections(file):
        with file.open('rb') as f:
            elf=ELFFile(f);return {sec.name:[sec['sh_addr'],sec['sh_size'],sha(sec.data())] for sec in elf.iter_sections() if sec['sh_flags']&2}
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for tag in ('base','entry','records'):
        if tag!='base':
            patch=r/(tag+'.patch');assert sha(patch.read_bytes())==s[tag]['sha256'];run('git','-C',base,'apply','--index',patch);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==s[tag]['tree']
        objs={n:sha(sp.check_output(['ar','p',lib,n])) for n in get('ar','t',lib).splitlines()}
        if tag=='base':old=objs
        assert set(objs)==set(old)
        delta=sorted(n for n in objs if old.get(n)!=objs[n])
        assert delta==([] if tag=='base' else ['X86MemoryFallback32.c.o']),(tag,delta)
        exe=w/'guard';run('clang','-O2','-std=gnu11','-DCAPSTONE_USE_SYS_DYN_MEM','-DCAPSTONE_HAS_X86','-I',base/'include','-I',base/'tests/unit',r/'guard.c',lib,'-lm','-o',exe)
        count=int(get(exe));assert count==609756
        save('guard-'+tag,dict(comparisons=count))
        exe=w/('score-'+tag);run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        layouts[tag]=sections(exe);imgs[tag]=dict(archive=sha(lib.read_bytes()),score=sha(exe.read_bytes()),changed=delta)
        if tag=='base':assert imgs[tag]['score']==sha((w/'runner').read_bytes())
        tool=w/('ranges-'+tag);run('clang++','-std=c++17','-O2','-I',base/'include',r/'ranges.cpp',lib,ice_lib,*flags,'-o',tool)
        exe=w/('att-'+tag);run('clang++',w/'att.o',lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        imgs[tag]['att']=sha(exe.read_bytes())
        known=json.loads((r/'known-images.json').read_bytes()).get(tag)
        if known:assert all(imgs[tag][k]==known[k] for k in ('archive','score','att','changed')),(tag,imgs[tag],known)
    save('images',imgs)
    ref=json.loads((r/'extensions.json').read_bytes());blob=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url']]);assert sha(blob)==ref['package']
    domain=json.loads((r/'verified-domains.json').read_text());ranges={};results={};isa=platform.machine();os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    programs={stem:FixedProgram(w,stem,save) for stem in ('score','att')}
    with zipfile.ZipFile(io.BytesIO(blob)) as pkg:
        for name,shape in ref['modules'].items():
            raw=pkg.read(name);pe=struct.unpack_from('<I',raw,60)[0];n=struct.unpack_from('<H',raw,pe+6)[0];opt=struct.unpack_from('<H',raw,pe+20)[0];a=pe+24+opt
            off,=[i for i in range(a,a+40*n,40) if raw[i:i+8].rstrip(b'\0')==b'.text']
            size,rva,_,pos=struct.unpack_from('<IIII',raw,off+8);body=raw[pos:pos+size];assert sha(raw)==shape['file_sha256'] and sha(body)==shape['text_sha256'] and len(body)==shape['bytes']
            f=w/(name+'.bin');f.write_bytes(body);addr=shape['base'];rr={};ranges[name]=rr
            for tag in s:
                idx=w/(name+'.'+tag+'.tsv');vals=list(map(int,get(w/('ranges-'+tag),f,str(addr),idx).split()));total,matched,accepted,rejected,nspan,ncs,nice=vals
                expected=domain[name]['fixed/public']
                assert total==matched==size==expected['equal_bytes'] and nspan==1 and ncs==nice==expected['capstone'] and [accepted,rejected]==[expected['accepted'],expected['rejected']]
                rr[tag]=vals
            assert all(row==rr['base'] for row in rr.values())
            for cohort in ('score','att'):
                idx=w/(name+'.base.tsv');count=rr['base'];stages=list(s);fixed=programs[cohort]
                for mode in [1,2]:
                    engs=['private','capstone','iced','fast'] if cohort=='score' else ['private','capstone']
                    labels=[(tag,eng,suffix) for tag in stages for eng in engs for suffix in ('','-copy')]
                    def sample(t,n):
                        tag,eng,suffix=t
                        v=list(map(int,get('setarch',isa,'-R',fixed.select(tag+suffix),eng,str(mode),str(n),f,idx,'32').split()))
                        assert len(v)==6 and min(v[:2])>0;return v
                    first={t:sample(t,1) for t in labels};eq=first[labels[0]][2:5];assert all(z[2:5]==eq for z in first.values()) and eq[:2]==count[2:4]
                    reps=max(1,math.ceil(5e6/min(z[0] for z in first.values())));truths={t:sample(t,reps)[2:] for t in labels}
                    assert all(z==truths[(stages[0],t[1],'')] for t,z in truths.items())
                    key='/'.join((cohort,name,str(mode)));rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key);blocks=[]
                    for _ in range(15):
                        rng.shuffle(labels);z={}
                        for t in labels+labels[::-1]:
                            v=sample(t,reps);assert v[2:]==truths[t];tag=t[0]+'/'+t[1]+t[2];acc=z.setdefault(tag,[0,0]);acc[0]+=v[0];acc[1]+=v[1]
                        blocks.append(z)
                    results[key]=dict(reps=reps,counters=eq,blocks=blocks);save('timings',results)
            save('matched',ranges)
    assert len(ranges)==11 and len(results)==44
    save('complete',dict(complete=True,source=s,images=imgs,modules=len(ranges),timed=len(results)))

