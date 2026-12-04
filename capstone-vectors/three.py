from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
import hashlib,json,math,os,platform,random,shutil,subprocess as sp

def group(r,w,base,build,lib,ice,flags,save,manifest,cases):
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    src=json.loads((r/'source.json').read_bytes())
    proof=json.loads((r/'proven.json').read_bytes())
    host=platform.machine()
    assert host=='x86_64'
    def metadata(file):
        with file.open('rb') as f:
            elf=ELFFile(f)
            sections={s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()] for s in elf.iter_sections() if s['sh_flags']&2 and s.name!='.bss'}
            funcs={}
            for s in elf.get_section_by_name('.symtab').iter_symbols():
                idx=s['st_shndx']
                if s['st_info']['type']!='STT_FUNC' or not isinstance(idx,int):continue
                section=elf.get_section(idx)
                if section.name=='.cs_x86_amd64_text':continue
                if section.name.startswith('.cs_x86') or s.name in ('cs_disasm_iter','cs_decode_full_insn','X86_getInstruction','decodeInstructionFull'):
                    funcs.setdefault(s.name,[]).append((s['st_value'],s['st_size']))
            return sections,{k:sorted(v) for k,v in funcs.items()}
    anchors=('base','entry')
    hot='.cs_x86_amd64_text'
    rebuilds={};layouts={};opts={}
    for tag in anchors:
        if tag!='base':
            f=r/'entry.patch';assert sha(f)==src[tag]['sha256'];run('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree'] and sha(lib)==proof[tag]['archive']
        so=w/(tag+'.so')
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
        def link(stem,extra):
            exe=w/(stem+'-'+tag);run('clang++',w/'driver.o',lib,ice,*flags,*extra,'-o',exe)
            return exe
        exe=link('natural',[])
        assert sha(exe)==proof[tag]['score']
        candidate=metadata(exe)
        layouts['natural/'+tag]=candidate
        if tag=='base':
            origin=candidate[0];start=origin[hot][0]
            # A separate output address for the long-mode writer preserves its
            # original page offset and leaves room for growth without padding code.
            opts['separate']=['-Wl,--section-start='+hot+'='+hex(start+0x4000000)]
            # Explicitly place all named backend sections for linkers which insert
            # other orphan sections at the same default insertion point.
            opts['grouped']=[]
            for k,(addr,size,_) in origin.items():
                if not k.startswith('.cs_'):continue
                target=addr+0x4000000+(0x200000 if addr>start else 0)
                opts['grouped'].append('-Wl,--section-start='+k+'='+hex(target))
        for stem,extra in opts.items():
            out=link(stem,extra);layouts[stem+'/'+tag]=metadata(out)
    def evidence(stem):
        (old,of),(new,nf)=[layouts[stem+'/'+tag] for tag in anchors]
        assert old.keys()==new.keys()
        relevant=sorted(k for k in old if k in ('.text','.rodata') or k.startswith('.cs_'))
        changes={k:[old[k][:2],new[k][:2]] for k in relevant if k!=hot and old[k][:2]!=new[k][:2]}
        moved=sorted(k for k in set(of)|set(nf) if of.get(k)!=nf.get(k))
        blob={k:old[k][2]==new[k][2] for k in relevant if k in ('.cs_x86_i386_text','.cs_x86_i386_rodata','.cs_x86_memory_fallback32_text','.cs_x86_register_fallback32_text')}
        return dict(positions=changes,moved_functions=moved,identical_i386_sections=blob,amd64=[old[hot][:2],new[hot][:2]],
                    matched=not changes and not moved and all(blob.values()))
    controls={stem:evidence(stem) for stem in ['natural','separate','grouped']}
    save('placement',controls)
    assert controls['natural']['positions']['.cs_x86_i386_text'][1][0]-controls['natural']['positions']['.cs_x86_i386_text'][0][0]==160
    chosen=next((x for x in opts if controls[x]['matched']),None)
    assert chosen is not None,controls
    for tag in anchors:
        shutil.copyfile(w/(chosen+'-'+tag),w/('placed-'+tag))
        for stem in ('natural','placed'):shutil.copyfile(w/(stem+'-'+tag),w/(stem+'-'+tag+'-copy'))
        for stem in opts:(w/(stem+'-'+tag)).unlink()
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,[w/'base.so',w/'entry.so'],get,json.loads((r/'published-panels.json').read_bytes()),'natural-entry','natural-base');save('panels',panels)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});save('cpu',json.loads(get('lscpu','-J')))
    drivers={k:FixedProgram(w,k,save) for k in ('natural','placed')}
    results={}
    for name in ('cpython-pe32','lzma-pe32','putty-32-0.85','sqlite-pe32','jpeg-avx2-i386','libmvec-amd64','openssl-ifma'):
        _,data,index,bits=cases[name+'/0']
        for mode in (1,2):
            labels=[(s,t+c) for s in drivers for t in anchors for c in ('','-copy')]
            def visit(label,n):
                stem,tag=label
                return list(map(int,get('setarch',host,'-R',drivers[stem].select(tag),'private',str(mode),str(n),data,index,bits).split()))
            initial={k:visit(k,1) for k in labels}
            assert all(v[2:]==initial[labels[0]][2:] for v in initial.values())
            n=max(1,math.ceil(8e6/min(v[0] for v in initial.values())));expected=visit(labels[0],n)[2:];blocks=[]
            for block in range(25):
                order=labels.copy();random.Random(f'{name}/{mode}/{block}').shuffle(order);times={}
                for lab in order+order[::-1]:
                    v=visit(lab,n);assert v[2:]==expected;times.setdefault('/'.join(lab),[]).append(v[:2])
                blocks.append({k:[x+y for x,y in zip(t[0],t[1])] for k,t in times.items()})
            results[name+'/'+str(mode)]=dict(expected=expected,blocks=blocks)
    save('timings',results);save('complete',dict(complete=True,source=src,images=proof,selected=chosen,matched=True,cases=len(results)))
