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
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        assert set(objs)==set(ref)
        delta=sorted(n for n in ref if ref[n]!=objs[n]);assert delta==([] if tag=='base' else ['X86DisassemblerDecoder.c.o'] if tag=='entry' else ['X86Disassembler.c.o','X86DisassemblerDecoder.c.o','X86Module.c.o']),(tag,delta)
        normal={}
        for sym in ('X86_getInstruction','X86_getInstructionAfterExtensions','decodeInstructionFull','decodeInstructionScan','X86_getInstructionScanResult','cs_disasm_iter'):
            obj='X86DisassemblerDecoder.c.o' if sym not in ('X86_getInstruction','X86_getInstructionAfterExtensions') else 'X86Disassembler.c.o'
            unit=w/'decoder-shape.o';unit.write_bytes(sp.check_output(['ar','p',lib,obj]))
            normal[sym]=get('objdump','-dr','--no-show-raw-insn','--disassemble='+sym,unit)
            assert '<'+sym+'>:' in normal[sym]
        save('decoder-shapes-'+tag,normal)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    assert isa=='x86_64';pair=[w/'base.so',w/'records.so']
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'guard16.cpp','-ldl','-o',w/'guard16')
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'compare.cpp','-ldl','-o',w/'opts')
    all_guards={}
    for label in ('entry','records'):
        pair16=[w/'base.so',w/(label+'.so')]
        result=list(map(int,get(w/'guard16',*pair16).split()));opts=json.loads(get(w/'opts',*pair16,'options'));assert result==[31457280,19951668] and opts['records']==28375 and opts['callback_events']==6
        all_guards[label]=dict(guard=result,options=opts)
    save('guards',all_guards)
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

    if isa=='x86_64':
        from firmware_inputs import firmware
        bios,spans,evidence=firmware(w,images)
        previous=json.loads((r/'firmware-reference.json').read_bytes())
        assert all(evidence[k]==previous[k] for k in ('source','extents','code_bytes','code_sha256','extent_sha256','records')),(evidence,previous)
        save('seabios',evidence)
    # Verify the complete PE32 image before taking its real-mode entry through DOS exit.
    import struct
    pe=w/'putty-32-0.85.exe'
    if not pe.exists():
        spec=next(z for z in json.loads((r/'pe-images.json').read_bytes()) if z['name']=='putty-32-0.85')
        run('curl','--fail','--silent','--show-error','--location','--retry','4','--retry-all-errors','--max-time','180','--output',pe,spec['source'])
    data=pe.read_bytes()
    assert hashlib.sha256(data).hexdigest()=='4c70267ca03a00ea761ec358498b990a7221decb36eace9b7dbe6a751be0fb3b' and data[:2]==b'MZ'
    word=lambda off:struct.unpack_from('<H',data,off)[0];entry=16*(word(8)+word(22))+word(20)
    stub=bytes.fromhex('0e1fba0e00b409cd21b8014ccd21');assert data[entry:entry+len(stub)]==stub
    index=w/'dos-entry.tsv';index.write_text(f'{entry} {len(stub)} 0\n')
    for mode in range(3):cases['putty-dos-stub/'+str(mode)]=(mode,pe,index,'16')
    import tarfile,subprocess
    boot=json.loads((r/'boot-inputs.json').read_bytes());pkg=w/'syslinux.deb'
    run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','150','--output',pkg,boot['package'])
    assert sha(pkg)==boot['package_sha256']
    audit={}
    for label,spec in boot['images'].items():
        fname=w/(label+'.bin')
        member=spec['member']
        arname=get('ar','t',pkg).splitlines();data,=[m for m in arname if m.startswith('data.tar')]
        import io
        with tarfile.open(fileobj=io.BytesIO(sp.check_output(['ar','p',pkg,data]))) as tar:
            fname.write_bytes(tar.extractfile(member).read())
        assert sha(fname)==spec['binary_sha256'] and fname.stat().st_size==spec['bytes']
        ix=w/(label+'.tsv');ix.write_text(''.join('%d %d %d\n'%tuple(span) for span in spec['ranges']))
        for mode in range(3):cases[label+'/'+str(mode)]=(mode,fname,ix,'16')
    for case in ('putty-dos-stub','mbr','gptmbr'):
        _,data,index,bits=cases[case+'/0']
        for tag in stages:
            lines=get(w/('score-'+tag),'audit','0','1',data,index,bits);rows=[list(map(int,s.split())) for s in lines.splitlines()]
            assert all(z[3]==z[4] and z[1]==z[5] for z in rows) and sum(z[3] for z in rows)>0
            audit[case+'/'+tag]=rows
        assert all(audit[case+'/base']==audit[case+'/'+tag] for tag in stages[1:])
    save('boot-boundaries',audit)
    for i in range(3):cases['seabios16/'+str(i)]=(i,bios,spans,'16')
    from instrument import audit
    audit(r,w,base,build,lib,cases,save)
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
    fixtures=('seabios16','mbr','gptmbr','putty-dos-stub','jpeg-avx2-i386','cpython-pe32','putty-32-0.85','libmvec-amd64','openssl-ifma','putty-complete')
    for name in fixtures:
        for mode in range(3):
            _,f,ix,bits=cases[name+'/'+str(mode)]
            time('score/'+name+'/'+str(mode),'score',['private','capstone','iced']+(['fast'] if mode else []),lambda eng,n:[eng,str(mode),str(n),f,ix,bits])
            if mode and name in ('seabios16','cpython-pe32','libmvec-amd64','mbr'):
                time('att/'+name+'/'+str(mode),'att',['private','capstone'],lambda eng,n:[eng,str(mode),str(n),f,ix,bits])
    assert len(obs)==38
    save('complete',dict(complete=True,source=src,isa=isa,images=images,cases=len(obs),iced=m['iced_revision']))
