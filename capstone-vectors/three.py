from pathlib import Path
import hashlib, io, json, math, os, platform, random, shutil, subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
from pe_vectors import prepare

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    read=lambda f:json.loads(f.read_bytes())
    digest=lambda raw:hashlib.sha256(raw).hexdigest()
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    source=read(r/'source.json');host=platform.machine()
    frozen=read(r/'known-images.json')[host]
    pe=prepare(w,read(r/'pe-inputs.json'))
    assert pe['dll']==read(r/'pe-inputs.json')['dll']
    expected=read(r/'ppc-inputs.json')
    package,=[v for v in read(r/'training.json') if v['arch']=='ppc64el']
    deb=w/'coreutils.deb'
    run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',package['url'],'-o',deb)
    assert digest(deb.read_bytes())==package['package_sha256']==read(r/'previous-inputs.json')['ppc64el']['package']
    for key, expected_file in expected.items():
        binary=deb_binary(deb,key.split('-',1)[1]);sec=ELFFile(io.BytesIO(binary)).get_section_by_name('.text');raw=sec.data()
        assert [digest(binary),digest(raw),len(raw),sec['sh_addr']]==[expected_file[k] for k in ('binary','text','bytes','address')]
        (w/(key+'.text')).write_bytes(raw)
    deb.unlink()
    ar={};programs={};added='X86I386PackedMemory.c.o';order={}
    def image(exe):
        from writer_layout import capture
        detail=capture(exe)
        with exe.open('rb') as f:
            elf=ELFFile(f)
            sections={s.name:[s['sh_addr'],s['sh_size']] for s in elf.iter_sections() if s.name.startswith('.cs_') or s.name in ('.text','.rodata')}
        return dict(sha=digest(exe.read_bytes()),sections=sections,code={k:v for k,v in detail['sections'].items() if k.startswith('.cs_') or k in ('.text','.rodata')},functions=detail['functions'])
    for tag,node in source.items():
        patch=r/(tag+'.patch');assert digest(patch.read_bytes())==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        seq=get('ar','t',lib).splitlines();assert len(seq)==len(set(seq))
        order[tag]=seq
        ar[tag]=dict(archive=digest(lib.read_bytes()),objects={n:digest(sp.check_output(['ar','p',lib,n])) for n in seq})
        if tag in frozen:assert ar[tag]['archive']==frozen[tag]
        if tag=='base':
            run('clang++','-std=c++17','-O2','-I',base/'include',r/'ppc-records.cpp','-ldl','-o',w/'ppc-compare')
        so=w/(tag+'.so');run('clang','-fPIC','-shared','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
        if host=='x86_64':
            run('clang','-O2','-std=c11','-DCAPSTONE_HAS_POWERPC','-DCAPSTONE_HAS_MIPS','-I',base,'-I',base/'include',r/'ppc-names.c',lib,'-lm','-o',w/'names')
            count=int(get(w/'names'));assert count==275204,count
            save('alias-names-'+tag,dict(comparisons=count))
        run('clang++','-std=c++17','-O2','-I',base/'include',r/'hits.cpp',lib,'-lm','-o',w/'hits')
        import re
        value=33
        tab=(base/'arch/PowerPC/PPCGenAliasNameIndex.inc').read_text()
        mask=int(re.search(r'PPC_ALIAS_BUCKET_MASK (\d+)',tab)[1])
        rows=[(int(a),int(b),name) for a,b,name in re.findall(r'\{ PPC_INS_ALIAS_\w+, (\d+), (\d+), "([^"\n]+)"',tab)]
        assert len(rows)==686
        scores={};freqs={}
        for name,info in expected.items():
            pairs=dict(line.rsplit('\t',1) for line in get(w/'hits',w/(name+'.text'),str(info['address'])).splitlines())
            counts={s:int(v) for s,v in pairs.items()};freqs[name]=counts
            probes=0
            for key,hits in counts.items():
                h=0
                for c in key.encode('ascii'):h=(h*value+c)&mask
                index=rows[h][0]
                while index:
                    probes+=hits;_,following,other=rows[index-1]
                    if other==key:break
                    index=following
                assert index,(tag,key)
            assert sum(counts.values())>0
            scores[name]=dict(successful=sum(counts.values()),chain_probes=probes)
        save('name-work-'+tag,scores);save('name-frequencies-'+tag,freqs)
        domain={}
        for name,info in expected.items():
            v=list(map(int,get(w/'ppc-compare',w/'base.so',so,w/(name+'.text'),str(info['address'])).split()))
            assert len(v)==3 and v[0]>=6*(v[1]+v[2]) and min(v)>0,v
            domain[name]=v
        save('semantic-'+tag,domain)
        programs[tag]={}
        for api,force in [('public',[]),('widths',['-Wl,-u,X86_disasmIter32','-Wl,-u,X86_disasmIterText'])]:
            exe=w/(api+'-'+tag)
            run('clang++','-std=c++17','-O3','-I',base/'include',r/'public-only.cpp',*force,lib,*flags,'-o',exe)
            programs[tag][api]=image(exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        exe=w/('intel-'+tag)
        run('clang++','-std=c++17','-O3','-DNDEBUG','-I',base,'-I',base/'include',r/'intel-driver.cpp',lib,ice_lib,*flags,'-o',exe)
        programs[tag]['intel']=image(exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
    assert order['base']==order['entry']==order['records']
    if host=='x86_64':
        for tag in ('entry','records'):
            delta=[k for k,v in ar[tag]['objects'].items() if v!=ar['base']['objects'][k]]
            assert set(delta)=={'PPCMapping.c.o'},delta
    else:
        assert host=='aarch64' and ar['base']==ar['entry']==ar['records'] and programs['base']==programs['entry']==programs['records']
    changes={}
    for tag in ('entry','records'):
        for api in ('public','widths','intel'):
            baseline=w/(api+'-base');candidate=w/(api+'-'+tag)
            a,b=baseline.read_bytes(),candidate.read_bytes()
            assert len(a)==len(b)
            if a==b:
                changes[api+'/'+tag]=dict(bytes=0);continue
            with baseline.open('rb') as f:
                elf=ELFFile(f);sym=elf.get_section_by_name('.symtab')
                matches=[s for s in sym.get_symbol_by_name('insn_alias_mnem_map') if s['st_size']==687*16]
                symbol,=matches;sec=elf.get_section(symbol['st_shndx'])
                begin=symbol['st_value']-sec['sh_addr']+sec['sh_offset'];end=begin+symbol['st_size']
                note=elf.get_section_by_name('.note.gnu.build-id')
                note_first=note['sh_offset'];note_end=note_first+note['sh_size']
            different=[i for i,(l,r0) in enumerate(zip(a,b)) if l!=r0 and not note_first<=i<note_end]
            assert different and all(begin<=i<end and 4<=(i-begin)%16<8 for i in different),(api,tag,len(different),begin,end)
            changes[api+'/'+tag]=dict(bytes=len(different),only_first_and_next=True)
    save('changed-image-data',changes)
    save('programs',programs);save('archives',ar);save('order',order)
    # An unchanged linked program has exactly the same instructions and layout.
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    reports={}
    sets={'public':{},'widths':{},'intel':{}}
    for name,q in expected.items():
        for mode in ([1,2] if name.endswith(('ls','cat')) else [1]):
            for api in ('widths','public'):
                sets[api][name+'/'+str(mode)]=['ppc64el',w/(name+'.text'),str(mode),None,str(q['address'])]
    for sample in pe['sets']:
        sets['intel'][sample+'/2']=['private','2',None,w/'libjpeg-pe32.text',w/(sample+'.tsv'),'32']
    for api,work in sets.items():
        images={tag:t[api]['sha'] for tag,t in programs.items()}
        if len(set(images.values()))==1:continue
        selector=FixedProgram(w,api,save,tuple(source));labels=[s+c for s in source for c in ('','-copy')]
        for name,args in work.items():
            def time_one(label,reps):
                result=list(map(int,get('setarch',host,'-R',selector.select(label),*[str(reps) if a is None else a for a in args]).split()))
                assert len(result)==6 and min(result[:3])>0
                return result
            first={t:time_one(t,1) for t in labels};assert len({tuple(z[2:]) for z in first.values()})==1
            n=max(1,math.ceil(10e6/min(z[0] for z in first.values())));truth=time_one('base',n)[2:];blocks=[]
            rng=random.Random(api+name+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
            for _ in range(19):
                rng.shuffle(labels);row={}
                for label in labels+labels[::-1]:
                    z=time_one(label,n);assert z[2:]==truth
                    cell=row.setdefault(label,[0,0]);cell[0]+=z[0];cell[1]+=z[1]
                blocks.append(row)
            reports[api+'/'+name]=dict(reps=n,truth=truth,blocks=blocks)
            save('timings',reports)
    save('timings',reports);save('complete',dict(complete=True,isa=host,source=source,pe=pe,ppc=expected,known=frozen))
