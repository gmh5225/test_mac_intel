from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
from public_clients import link
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a,env=None):return sp.check_output(a,text=True,env=env).strip()
    def run(*a):sp.run(a,check=True)
    src=json.loads((r/'source.json').read_bytes());stages=('base','records');selected='records';images={};isa=platform.machine()
    control=json.loads((r/'base-images.json').read_bytes())[isa]
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        added=sorted(set(objs)-set(ref));assert not set(ref)-set(objs) and added==(['X86PostPrinter.c.o'] if tag=='records' else []),(tag,added)
        if tag=='records':
            run('python3','-B',base/'suite/synctools/x86_operand_specializations.py','--check')
            obj=w/'postprinter.o';obj.write_bytes(sp.check_output(['ar','p',lib,'X86PostPrinter.c.o']))
            with obj.open('rb') as fh:
                elf=ELFFile(fh);gate={k:[elf.get_section_by_name(k)['sh_size'],hashlib.sha256(elf.get_section_by_name(k).data()).hexdigest()] for k in ('.cs_x86_postprinter_text','.cs_x86_postprinter_data')}
                assert all(v[0]>0 for v in gate.values());save('vex-sections',gate)
        mapper=w/'mapping.o';mapper.write_bytes(sp.check_output(['ar','p',lib,'X86Mapping.c.o']))
        with mapper.open('rb') as fh:
            elf=ELFFile(fh);save('mapping-sections-'+tag,{sec.name:[sec['sh_size'],hashlib.sha256(sec.data()).hexdigest()] for sec in elf.iter_sections() if sec['sh_flags']&2 and sec['sh_type']=='SHT_PROGBITS'})
        delta=sorted(n for n in ref if ref[n]!=objs[n]);assert delta==(['X86Mapping.c.o'] if tag!='base' else []),(tag,delta)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta,added=added)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        mask=w/'mask-width'
        run('clang','-O2','-I',base/'include',base/'tests/unit/x86_kmask_width.c',lib,'-lm','-o',mask)
        run(mask)
        if tag=='records':
            from mask_mutation import change_and_check
            save('mask-mutation',change_and_check(base,build,lib,mask,img['archive'],run))
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    save('images',images)
    for stem in ('real-full','compare'):
        run('clang++','-O2','-std=c++17','-I',base/'include',r/(stem+'.cpp'),'-ldl','-o',w/stem)
    pair=[w/'base.so', w/'records.so'];proof={};modes={}
    for f,n in (('vex3-domain',11796480),('vex2-private-domain',13107200)):
        run('clang++','-O2','-std=c++17','-I',base/'include',r/(f+'.cpp'),'-ldl','-o',w/f)
        for route in ('private','public'):
            env=dict(os.environ,PUBLIC_VEX_DETAIL='1') if route=='public' else os.environ
            v=list(map(int,get(w/f,*pair,env=env).split()));assert v[0]==n and min(v)>0;proof[route+'/'+f]=v
    opts=json.loads(get(w/'compare',*pair,'options'));assert opts['records']==28375 and opts['callback_events']==6
    for key in ('putty-32-0.85','putty-64-0.85','openssl-ifma','libmvec-amd64','jpeg-avx2-i386','libssl3t64-i386'):
        _,raw,ix,bits=cases[key+'/0']
        for style in range(8):
            v=list(map(int,get(w/'real-full',*pair,raw,ix,bits,str(style)).split()));assert v[0]>0;modes[key+'/'+str(style)]=v
    save('semantics',dict(domain=proof,options=opts,real=modes))
    original_cases=dict(cases)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    refs=json.loads((r/'reference-spans.json').read_bytes())[isa];spans={}
    for key,(mode,data,index,bits) in cases.items():
        if mode:continue
        raw=get(w/'score-records','audit','0','1',data,index,bits);lines=[list(map(int,k.split())) for k in raw.splitlines()];assert all(s[3]==s[4] and s[5]==s[1] for s in lines)
        spans[key]=[hashlib.sha256(raw.encode()).hexdigest(),len(lines),sum(s[4] for s in lines)]
    assert spans==refs;save('spans',spans);save('cpu-model',json.loads(get('lscpu','-J')))
    targets={stem:FixedProgram(w,stem,save) for stem in ('api','score','att')};obs={}
    def time(key,stem,engines,form):
        labels=[(tag,eng,copy) for eng in engines for tag in (('records',) if eng in ('fast','iced') else stages) for copy in ('','-copy')]
        def visit(label,n):
            tag,eng,copy=label;exe=targets[stem].select(tag+copy)
            return list(map(int,get('setarch',isa,'-R',exe,*form(eng,n)).split()))
        reps=1;first={t:visit(t,1) for t in labels}
        while min(min(v[:2]) for v in first.values())<25000:
            reps*=4;first={t:visit(t,reps) for t in labels}
        assert len({tuple(v[2:5]) for v in first.values()})==1,(key,first)
        reps=max(1,math.ceil(5e6*reps/min(v[0] for v in first.values())))
        want={t:visit(t,reps)[2:] for t in labels}
        for tag,eng,copy in labels:
            assert want[tag,eng,copy]==want[tag,eng,'']
            if eng not in ('fast','iced'):assert want[tag,eng,'']==want['base',eng,'']
        blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
        for _ in range(17):
            rng.shuffle(labels);blk={}
            for t in labels+labels[::-1]:
                v=visit(t,reps);assert min(v[:2])>0 and v[2:]==want[t]
                j=blk.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);j[0]+=v[0];j[1]+=v[1]
            blocks.append(blk)
        obs[key]=dict(reps=reps,blocks=blocks);save('timings',obs)
    for key,(mode,f,ix,bits) in cases.items():
        eng=['private','capstone','iced']+(['fast'] if mode else [])
        time('score/'+key,'score',eng,lambda engine,n:[engine,str(mode),str(n),f,ix,bits])
        if mode and key.rsplit('/',1)[0] in ('openssl-ifma','putty-32-0.85','putty-complete','jpeg-avx2-i386','libssl3t64-i386','libmvec-amd64'):
            time('att/'+key,'att',['private','capstone'],lambda engine,n:[engine,str(mode),str(n),f,ix,bits])
    inputs={}
    for sample in json.loads((r/'training.json').read_bytes()):
        arch=sample['arch'];deb=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','180','--output',deb,sample['url']);assert sha(deb)==sample['package_sha256']
        elf=deb_binary(deb,'ls');deb.unlink();section=ELFFile(io.BytesIO(elf)).get_section_by_name('.text');f=w/(arch+'-foreign.bin');f.write_bytes(section.data());addr=str(section['sh_addr'])
        inputs[arch]=dict(package=sample['package_sha256'],binary=hashlib.sha256(elf).hexdigest(),text=sha(f),bytes=f.stat().st_size)
        for mode in range(3):
            time('api/'+arch+'/'+str(mode),'api',['public'],lambda eng,n:['aarch64' if arch=='arm64' else arch,f,str(mode),str(n),addr])
    for name in ('putty-32-0.85','putty-64-0.85','libmvec-amd64','jpeg-avx2-i386','libssl3t64-i386'):
        _,f,ix,bits=cases[name+'/0'];addr,={int(row.split()[2])-int(row.split()[0]) for row in ix.read_text().splitlines()}
        for mode in range(3):
            time('api/'+name+'/'+str(mode),'api',['public'],lambda eng,n:['i386' if bits=='32' else 'amd64',f,str(mode),str(n),str(addr)])
    assert len(obs)==69 and len(inputs)==5
    save('foreign-fixtures',inputs);save('complete',dict(complete=True,source=src,isa=isa,images=images,cases=len(obs),iced=m['iced_revision']))

