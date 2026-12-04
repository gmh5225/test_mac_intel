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
    src=json.loads((r/'source.json').read_bytes());stages=('base','entry','records');selected='records';images={};isa=platform.machine()
    control=json.loads((r/'base-images.json').read_bytes())[isa]
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    solo_images={}
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base/'include','-c',r/'riscv-options.cpp','-o',w/'riscv-options.o')
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        assert set(objs)==set(ref)
        delta=sorted(n for n in ref if ref[n]!=objs[n])
        if tag=='base':assert not delta
        required={'cs.c.o','X86DisassemblerDecoder.c.o','X86Sse64Output.c.o'}
        if tag!='base':required.add('X86Vex32Output.c.o')
        if tag!='base':assert set(delta)==required,delta
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        if tag=='base':assert img==json.loads((r/'measured-base.json').read_bytes())
        bindings={}
        for name in ('api','score','att'):
            with (w/(name+'-'+tag)).open('rb') as fd:
                elf=ELFFile(fd);sym=elf.get_section_by_name('.symtab')
                def address(n):
                    rows=[v['st_value'] for v in sym.get_symbol_by_name(n) or [] if v['st_info']['type']=='STT_FUNC']
                    assert len(rows)<=1,(name,n,rows)
                    return rows[0] if rows else None
                generic=address('cs_decode_full_insn');optional=address('X86_decodeLinkedRecord');private=address('X86_disasmIterText')
                assert generic and bool(private)==(name!='api'),(name,tag,generic,private)
                if tag=='base':assert optional is None
                else:assert optional and (optional==generic)==(name=='api'),(name,tag,optional,generic)
                sections={s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()] for s in elf.iter_sections() if s['sh_flags']&4 and s['sh_type']=='SHT_PROGBITS'}
                bindings[name]=dict(generic=generic,optional=optional,reader=private,sections=sections)
        save('linked-'+tag,bindings)
        if tag=='records':
            import shlex
            commands=json.loads((build/'compile_commands.json').read_bytes());recipe,=[z for z in commands if z['file'].endswith('/cs.c')]
            words=shlex.split(recipe['command']);assert '-DX86_LINKED_RECORD_SELECTION' in words
            def build_object(file,out):
                parts=list(words);parts[parts.index('-c')+1]=str(file);parts[parts.index('-o')+1]=str(out);parts[1:1]=['-I',str(base)]
                sp.run(parts,cwd=recipe['directory'],check=True)
            obj=w/'projection.o';build_object(r/'selection.c',obj);exe=w/'check-projection'
            run('clang',obj,lib,*flags,'-o',exe);values=list(map(int,get(exe).split()))
            assert len(values)==6 and values[0]==6*32769 and values[1]>0 and sum(values[2:])==values[0] and min(values[2:])>0,values
            c=(base/'cs.c').read_text();a=c.index('case CS_OPT_SKIPDATA:');b=c.index('case CS_OPT_SKIPDATA_SETUP:',a)
            block=c[a:b];line='select_iter_record(handle);';assert block.count(line)==1
            mut=w/'bad-selection.c';mut.write_text(c[:a]+block.replace(line,'(void)handle;')+c[b:])
            bad=w/'bad-selection.o';build_object(mut,bad);run('clang',obj,bad,lib,*flags,'-o',exe)
            z=sp.run([exe],capture_output=True,text=True);assert z.returncode==3 and 'routing mismatch' in z.stderr,(z.returncode,z.stderr)
            save('option-projection',dict(counts=values,mutation=z.stderr.strip()))

        exe=w/('options-'+tag);run('clang++',w/'riscv-options.o',lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    verified={}
    exe=w/'split-options';run('clang++','-std=c++17','-O2','-I',base/'include',r/'split-options.cpp','-ldl','-o',exe)
    for tag in ('entry','records'):
        row=json.loads(get(exe,w/'base.so',w/(tag+'.so'),'options'));assert row['records']==28375 and row['callback_events']==6 and row['reentrant_details']
        verified[tag]=row
    save('split-validation',verified)
    assert isa=='x86_64';pair=[w/'base.so',w/'records.so']
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'families.cpp','-ldl','-o',w/'families')
    guard={}
    for tag in ('entry','records'):
        for api in (0,1):
            out=list(map(int,get(w/'families',w/'base.so',w/(tag+'.so'),str(api)).split()))
            assert out[0]==10809344+4*2*8*32*256*2 and 0<out[2]<out[1]<out[0],out
            guard[tag+'/'+str(api)]=out
    save('family-guard',guard)
    original_cases=dict(cases)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    refs=json.loads((r/'reference-spans.json').read_bytes())[isa];spans={}
    for key,(mode,data,index,bits) in cases.items():
        if mode:continue
        raw=get(w/'score-records','audit','0','1',data,index,bits);lines=[list(map(int,k.split())) for k in raw.splitlines()];assert all(s[3]==s[4] and s[5]==s[1] for s in lines)
        spans[key]=[hashlib.sha256(raw.encode()).hexdigest(),len(lines),sum(s[4] for s in lines)]
    assert spans==refs;save('spans',spans);save('cpu-model',json.loads(get('lscpu','-J')))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,pair,get,json.loads((r/'published-panels.json').read_bytes()));save('pe32-panels',panels)

    from public_samples import check_public
    check_public(r,w,base,cases,save,isa)
    from riscv_modes import measure
    measure(r,w,save,isa)
    if isa=='x86_64':
        from firmware_inputs import firmware
        bios,spans,evidence=firmware(w,images)
        previous=json.loads((r/'firmware-reference.json').read_bytes())
        assert all(evidence[k]==previous[k] for k in ('source','extents','code_bytes','code_sha256','extent_sha256','records')),(evidence,previous)
        save('seabios',evidence)
    targets={stem:FixedProgram(w,stem,save) for stem in ('score','att')};obs={}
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
        if mode and (key.rsplit('/',1)[0] in panels or key.rsplit('/',1)[0] in ('openssl-ifma','putty-32-0.85','putty-complete','jpeg-avx2-i386','libssl3t64-i386','libmvec-amd64')):
            time('att/'+key,'att',['private','capstone'],lambda engine,n:[engine,str(mode),str(n),f,ix,bits])
    if isa=='x86_64':
        for mode in range(3):
            time('firmware/seabios16/'+str(mode),'score',['private','capstone','iced']+(['fast'] if mode else []),lambda eng,n:[eng,str(mode),str(n),bios,spans,'16'])
    assert len([k for k in obs if k.startswith('score/')])==39 and len([k for k in obs if k.startswith('firmware/')])==3
    save('complete',dict(complete=True,source=src,isa=isa,images=images,cases=len(obs),iced=m['iced_revision']))
