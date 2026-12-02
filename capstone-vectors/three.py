from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram

def get(*args):return sp.check_output(args,text=True).strip()
def sha(raw):return hashlib.sha256(raw).hexdigest()
def geometry(path):
    with path.open('rb') as stream:
        elf=ELFFile(stream)
        sections={s.name:(s['sh_addr'],s['sh_size'],sha(s.data())) for s in elf.iter_sections() if s['sh_flags']&4 and s['sh_size']}
        functions={}
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            if sym['st_info']['type']=='STT_FUNC' and sym['st_size'] and isinstance(sym['st_shndx'],int):
                section=elf.get_section(sym['st_shndx'])
                functions.setdefault(section.name+'/'+sym.name,[]).append((sym['st_value'],sym['st_size']))
        for vals in functions.values():vals.sort()
    return sections,functions

def group(r,w,src,build,lib,ice_lib,flags,save,m,cases):
    assert platform.machine()=='aarch64'
    spec=json.loads((r/'source.json').read_bytes())
    assert get('git','-C',src,'write-tree')==spec['base']['tree']
    order=get('ar','t',lib).splitlines()
    baseline,original=geometry(w/'runner')
    base_image=sha((w/'runner').read_bytes())
    intel='X86IntelInstPrinter.c.o';att='X86ATTInstPrinter.c.o'
    converted={name:w/('baseline-'+name) for name in (intel,att)}
    clean=w/'original';clean.mkdir()
    for name in converted:
        (clean/name).write_bytes(sp.check_output(['ar','p',lib,name]))
    patch=r/'entry.patch';assert sha(patch.read_bytes())==spec['entry']['sha256']
    get('git','-C',src,'apply','--index',patch);assert get('git','-C',src,'write-tree')==spec['entry']['tree']
    sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    leaf='X86FeaturePrinter.c.o';i386='X86Vex32Output.c.o';mem='X86MemoryFallback32.c.o';reg='X86RegisterFallback32.c.o'
    alias='AliasPatternLookup.c.o';vex='X86Vex2MemoryOutput.c.o'
    full=get('ar','t',lib).splitlines()
    assert [n for n in full if n!=leaf]==order
    for name in (intel,att):assert sp.check_output(['ar','p',lib,name])!=(clean/name).read_bytes()
    anchors=['before-first','before-intel','before-att','after-att','after-i386','after-reg','after-alias','after-vex',
             'att-intel-after-i386','intel-att-before-i386','after-reg-with-callers']
    protected=('.cs_x86_i386_text','.cs_x86_memory_fallback32_text','.cs_x86_register_fallback32_text')
    modes={'both':set(),'intel':{att},'att':{intel},'neither':{intel,att}}
    observations={};best=None
    for label,restore in modes.items():
        current=w/(label+'.a')
        shutil.copyfile(lib,current)
        if restore:get('ar','rD',current,*[clean/name for name in sorted(restore)])
        assert get('ar','t',current).splitlines()==full
        for name in (intel,att):
            assert (sp.check_output(['ar','p',current,name])==(clean/name).read_bytes())==(name in restore)
        specs={'default':[],'before-first':[('b',full[0],leaf)],'before-intel':[('b',intel,leaf)],'before-att':[('b',att,leaf)],
               'after-att':[('a',att,leaf)],'after-i386':[('a',i386,leaf)],'after-reg':[('a',reg,leaf)],'after-alias':[('a',alias,leaf)],'after-vex':[('a',vex,leaf)],
               'att-intel-after-i386':[('a',i386,att),('a',att,intel),('b',i386,leaf)],
               'intel-att-before-i386':[('b',i386,intel),('b',i386,att),('b',intel,leaf)],
               'after-reg-with-callers':[('a',reg,intel),('a',intel,att),('b',reg,leaf)]}
        for name,ops in specs.items():
            if label=='neither' and name!='default':continue
            ar=w/'arranged.a';shutil.copyfile(current,ar);expected=list(full)
            for pos,anchor,member in ops:
                get('ar','m'+pos+'D',anchor,ar,member)
                expected.remove(member);expected.insert(expected.index(anchor)+(pos=='a'),member)
            if ops:get('ar','sD',ar)
            assert get('ar','t',ar).splitlines()==expected
            exe=w/'actual'
            sp.run(['clang++',w/'driver.o',ar,ice_lib,*flags,'-o',exe],check=True)
            sections,symbols=geometry(exe);filehash=sha(exe.read_bytes())
            offsets={k:sections[k][0]-baseline[k][0] for k in protected}
            assert all(sections[k][1]==baseline[k][1] for k in protected)
            moves=sum(len(v) for k,v in original.items() if v!=symbols.get(k))
            changes=sum(sections[k][2]!=baseline[k][2] for k in protected)
            key=label+'/'+name
            observations[key]=dict(hash=filehash,offsets=offsets,relocated=moves,protected_byte_changes=changes,
                order=expected,edits=ops,formatters=label,leaf=sections.get('.cs_x86_feature_printer_entry'))
            if label=='both' and name=='default':shutil.copyfile(exe,w/'stock')
            if label=='neither':
                assert filehash==base_image,(filehash,base_image)
            if label in ('both','intel') and not any(offsets.values()):
                rank=(moves,changes,label!='both',len(ops),name)
                if best is None or rank<best[0]:
                    best=(rank,key);shutil.copyfile(exe,w/'qualified')
    save('geometry',observations)
    selected=best[1] if best else None
    save('selection',dict(selected=selected,criterion='Exact baseline address and size of each i386 reader, followed by the number of original functions moved.'))
    if selected:
        for stage,srcfile in [('base',w/'runner'),('stock',w/'stock'),('placed',w/'qualified')]:
            for copy in ('','-copy'):shutil.copyfile(srcfile,w/('score-'+stage+copy))
        os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
        target=FixedProgram(w,'score',save);times={}
        for engine in ('capstone','private'):
            for fixture in ('putty-32-0.85','jpeg-avx2-i386','libssl3t64-i386','openssl-ifma','libmvec-amd64'):
                for mode in (0,1,2):
                    label=engine+'/'+fixture+'/'+str(mode);_,raw,idx,bits=cases[fixture+'/'+str(mode)]
                    tags=[s+c for s in ('base','stock','placed') for c in ('','-copy')]
                    def visit(tag,n):return list(map(int,get('setarch',platform.machine(),'-R',target.select(tag),engine,str(mode),str(n),raw,idx,bits).split()))
                    first=[visit(t,1) for t in tags];assert len({tuple(x[2:]) for x in first})==1
                    n=max(1,math.ceil(6e6/min(x[0] for x in first)));expected=visit('base',n)[2:]
                    rng=random.Random(label+'eligible natural callers');blocks=[]
                    for _ in range(17):
                        rng.shuffle(tags);row={}
                        for t in tags+tags[::-1]:
                            v=visit(t,n);assert v[2:]==expected and min(v[:2])>0
                            b=row.setdefault(t,[0,0]);b[0]+=v[0];b[1]+=v[1]
                        blocks.append(row)
                    times[label]=dict(reps=n,oracle=expected,blocks=blocks);save('timings',times)
    save('complete',dict(complete=True,isa=platform.machine(),source=spec,observations=len(observations),selected=selected,reference=base_image))
