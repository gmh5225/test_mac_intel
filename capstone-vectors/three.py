"""Vary only archive order and a single output section using the original shipping objects."""
from pathlib import Path
import hashlib,json,platform,re,shutil,subprocess as sp
from writer_layout import capture

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    assert platform.machine()=='x86_64'
    get=lambda *a:sp.check_output(a,text=True).strip()
    run=lambda *a,**k:sp.run(a,check=True,**k)
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    desc=json.loads((r/'tail.json').read_bytes())
    baseline=json.loads((r/'base-images.json').read_bytes())['x86_64']
    natural=json.loads((r/'original-layouts.json').read_bytes())
    drivers={'score':w/'driver.o','api':w/'public.o','foreign':w/'foreign.o'}
    for key,filename in (('foreign','split-timing.cpp'),('api','public-only.cpp')):
        run('clang++','-O3','-std=c++17','-I',base/'include','-c',r/filename,'-o',drivers[key])
    def link(dataset,archive,path,extra=()):
        mapfile=w/'link.map'
        run('clang++',drivers[dataset],'-Wl,-Map='+str(mapfile),archive,*([ice_lib] if dataset=='score' else []),*flags,*extra,'-o',path)
        header=mapfile.read_text().split('Discarded input sections')[0]
        pulled=list(dict.fromkeys(re.findall(r'(?m)^\S*libcapstone\.a\(([^) ]+\.o)\)',header)))
        assert 'PPCInstPrinter.c.o' in pulled and len(pulled)>30
        return {'members':pulled,'layout':capture(path)}
    groups={}
    assignments={}
    def keep(dataset,tag,obs):
        digest=hashlib.sha256(json.dumps(obs,sort_keys=True).encode()).hexdigest()
        groups.setdefault(dataset,{}).setdefault(digest,obs)
        assignments.setdefault(dataset,{})[tag]=digest
    for stage in ('base','tail'):
        if stage=='tail':
            assert sha(r/'tail.patch')==desc['sha256'] and desc['parent']==m['base_commit']
            run('git','-C',base,'apply','--index',r/'tail.patch')
            assert get('git','-C',base,'write-tree')==desc['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        for dataset in drivers:
            path=w/(dataset+'-'+stage)
            obs=link(dataset,lib,path)
            for key in ('sections','functions'):assert obs['layout'][key]==natural[dataset][stage][key],(dataset,stage,key)
            if dataset=='score':assert obs['layout']['file']==natural[dataset][stage]['file']
            keep(dataset,stage,obs)
            if dataset=='foreign':shutil.copyfile(path,w/('foreign-'+stage+'-copy'))
    members=get('ar','t',lib).splitlines()
    leaf='X86ATTRegisterOutput.c.o'
    assert len(members)==len(set(members))==62 and members[-1]==leaf
    objects=w/'objects';objects.mkdir()
    run('ar','x',lib,cwd=objects)
    hashes={name:sha(objects/name) for name in members}
    assert {n for n in hashes if hashes[n]!=baseline['objects'].get(n)}=={'X86ATTInstPrinter.c.o',leaf}
    save('objects',dict(order=members,sha256=hashes,baseline=baseline['archive'],natural=sha(lib),ld=get('ld','--version').splitlines()[0]))
    archive=(w/'order')/'libcapstone.a';archive.parent.mkdir()
    elf=w/'order-image'
    for i in range(len(members)):
        order=members[:-1].copy();order.insert(i,leaf)
        archive.unlink(missing_ok=True)
        run('ar','rcsD',archive,*(objects/k for k in order))
        assert get('ar','t',archive).splitlines()==order
        for dataset in drivers:keep(dataset,str(i),link(dataset,archive,elf))
    save('link-groups',groups);save('assignments',assignments)
    # INSERT can reference default script sections. Give the executable orphans
    # their natural sequence explicitly before the default .fini section.
    script=w/'before-fini.lds'
    for dataset in drivers:
        sections=natural[dataset]['base']['sections']
        names=[k for k,v in sorted(sections.items(),key=lambda p:p[1][0]) if sections['.text'][0]<v[0]<sections['.fini'][0]]
        assert names[-1]=='.cs_arm_formatted_char' and all(n.startswith('.cs_') for n in names)
        names.append('.cs_x86_att_register_text')
        lines=['SECTIONS {']+[f'  {n} : {{ *({n}) }}' for n in names]+['} INSERT BEFORE .fini;']
        script.write_text('\\n'.join(lines)+'\\n')
        path=w/(dataset+'-late')
        obs=link(dataset,lib,path,['-Wl,-T,'+str(script)])
        keep(dataset,'late',obs)
        assert obs['layout']['sections']['.cs_x86_att_register_text'][0]>obs['layout']['sections']['.cs_arm_formatted_char'][0]
        if dataset=='foreign':shutil.copyfile(path,w/'foreign-late-copy')
    save('link-groups',groups);save('assignments',assignments)
    from foreign_program import compare
    compare(r,w,save)
    save('complete',dict(complete=True,positions=len(members),clients=list(drivers),candidates=len(groups['foreign']),source=desc,isa=platform.machine()))
