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
    for tag in ('base','entry','records'):
        if tag!='base':
            patch=r/(tag+'.patch');assert sha(patch.read_bytes())==s[tag]['sha256'];run('git','-C',base,'apply','--index',patch);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==s[tag]['tree']
        objs={n:sha(sp.check_output(['ar','p',lib,n])) for n in get('ar','t',lib).splitlines()}
        if tag=='base':old=objs
        assert set(objs)==set(old);delta=[n for n in objs if old[n]!=objs[n]]
        exe=w/('score-'+tag);run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        layouts[tag]=sections(exe);imgs[tag]=dict(archive=sha(lib.read_bytes()),score=sha(exe.read_bytes()),changed=delta)
        if tag=='base':assert imgs[tag]['score']==sha((w/'runner').read_bytes())
        tool=w/('ranges-'+tag);run('clang++','-std=c++17','-O2','-I',base/'include',r/'ranges.cpp',lib,ice_lib,*flags,'-o',tool)
        exe=w/'domain';run('clang','-O2','-std=c11','-DFIXED','-I',base/'include',r/'x87-domain.c',lib,'-o',exe)
        data=list(map(int,get(exe,'canonical' if tag=='base' else 'raw').split()));save('x87-'+tag,data)
        if tag=='base':truth=data
        else:assert data==truth
    assert set(layouts['base'])==set(layouts['entry']);save('images',imgs)
    delta={k:[v,layouts['entry'][k]] for k,v in layouts['base'].items() if v!=layouts['entry'][k]}
    save('x87-section-differences',delta)
    ref=json.loads((r/'extensions.json').read_bytes());blob=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url']]);assert sha(blob)==ref['package']
    domain=json.loads((r/'verified-domains.json').read_text());ranges={};results={};isa=platform.machine();os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    fixed=FixedProgram(w,'score',save)
    with zipfile.ZipFile(io.BytesIO(blob)) as pkg:
        for name,shape in ref['modules'].items():
            raw=pkg.read(name);pe=struct.unpack_from('<I',raw,60)[0];n=struct.unpack_from('<H',raw,pe+6)[0];opt=struct.unpack_from('<H',raw,pe+20)[0];a=pe+24+opt
            off,=[i for i in range(a,a+40*n,40) if raw[i:i+8].rstrip(b'\0')==b'.text']
            size,rva,_,pos=struct.unpack_from('<IIII',raw,off+8);body=raw[pos:pos+size];assert sha(raw)==shape['file_sha256'] and sha(body)==shape['text_sha256'] and len(body)==shape['bytes']
            f=w/(name+'.bin');f.write_bytes(body);addr=shape['base'];rr={};ranges[name]=rr
            for tag in s:
                idx=w/(name+'.'+tag+'.tsv');vals=list(map(int,get(w/('ranges-'+tag),f,str(addr),idx).split()));total,matched,accepted,rejected,nspan,ncs,nice=vals
                expected=domain[name]['base/public' if tag=='base' else 'fixed/public'];assert total==size and matched==expected['equal_bytes'] and ncs==expected['capstone'] and nice==domain[name]['fixed/public']['capstone']
                if tag!='base':assert total==matched and nspan==1 and [accepted,rejected]==[expected['accepted'],expected['rejected']]
                rr[tag]=vals
            for cohort in ('common','entire'):
                idx=w/(name+'.'+('base' if cohort=='common' else 'entry')+'.tsv')
                count=rr['base' if cohort=='common' else 'entry'];stages=['base','entry'] if cohort=='common' else ['entry','records']
                for mode in [1,2]:
                    engs=['private'] if cohort=='common' else ['private','capstone','iced','fast']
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

