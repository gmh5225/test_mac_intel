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
    oracle=json.loads((r/'oracle.json').read_bytes());assert sha(r/'oracle.patch')==oracle['sha256']
    get('git','-C',base,'apply','--index',r/'oracle.patch');assert get('git','-C',base,'write-tree')==oracle['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/'oracle.so')
    get('git','-C',base,'apply','-R','--index',r/'oracle.patch');assert get('git','-C',base,'write-tree')==src['base']['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        assert set(objs)==set(ref)
        delta=sorted(k for k,v in objs.items() if ref[k]!=v)
        assert set(delta)<=set(['RISCVDisassembler.c.o','RISCVDisassemblerExtension.c.o','RISCVInstPrinter.c.o']),(tag,delta)
        if tag=='base':assert not delta
        else:assert 'RISCVDisassembler.c.o' in delta
        if tag=='records':assert 'RISCVDisassemblerExtension.c.o' in delta
        risc={}
        for name in ('RISCVDisassembler.c.o','RISCVDisassemblerExtension.c.o'):
            f=w/name;f.write_bytes(sp.check_output(['ar','p',lib,name]))
            output=get('size','-A',f).splitlines()
            secs={fields[0]:int(fields[1]) for line in output if len(fields:=line.split())==3 and fields[0].startswith('.') and fields[1].isdigit()}
            funcs={a[-1]:int(a[1],16) for line in get('nm','-S','--defined-only',f).splitlines() if len(a:=line.split())==4 and a[2] in ('T','t')}
            risc[name]=dict(sections=secs,functions=funcs,text=sum(n for sec,n in secs.items() if sec.startswith('.text')))
        save('risc-object-'+tag,risc)
        client=w/('mode-'+tag)
        run('clang','-std=c11','-O2','-I',base/'include',r/'mode-only.c',lib,'-lm','-o',client)
        outcome=sp.run([client],capture_output=True,text=True)
        if tag=='base':assert outcome.returncode==1 and 'CORE-V mode 0' in outcome.stderr
        else:assert outcome.returncode==0,(tag,outcome.stderr)
        immediate=w/('immediates-'+tag)
        run('clang','-std=c11','-O2','-I',base/'include',r/'reserved-control.c',lib,'-lm','-o',immediate)
        bad=sp.run([immediate],capture_output=True,text=True)
        if tag=='base':assert bad.returncode==1 and '404372fb, immediate 8' in bad.stderr
        else:assert bad.returncode==0,(tag,bad.stderr)
        save('reserved-'+tag,dict(status=bad.returncode,first_difference=bad.stderr.strip()))
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        if tag=='base':assert img['att']==control['att'] and img['api']==control['api']
        exe=w/('options-'+tag);run('clang++',w/'riscv-options.o',lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        with (w/('att-'+tag)).open('rb') as st:
            ef=ELFFile(st);section=ef.get_section_by_name('.cs_riscv_corev_text')
            assert (section is not None)==(tag=='records')
            if section is not None:assert section['sh_size']>0
            sym=ef.get_section_by_name('.symtab')
            info={n:[s['st_value'] for s in sym.get_symbol_by_name(n) or [] if s['st_info']['type']=='STT_FUNC'] for n in ('X86_disasmIterText','X86_disasmIter32','cs_decode_full_insn','X86_ATT_printInst')}
            assert all(len(row)==1 for row in info.values())
            save('vendor-section-'+tag,dict(bytes=section['sh_size'] if section is not None else 0,addresses=info))

        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    assert isa=='x86_64';pair=[w/'base.so',w/'records.so']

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
