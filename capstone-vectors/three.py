from pathlib import Path
import hashlib,math,os,platform,random,shutil,statistics,subprocess as sp
from elftools.elf.elffile import ELFFile
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def get(*args):return sp.check_output(args,text=True).strip()
    def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
    def invoke(tool,*args):
        p=sp.run([tool,*args],stdout=sp.PIPE,stderr=sp.STDOUT,text=True)
        if p.returncode:
            save('tool-failure',dict(tool=str(tool),arguments=[str(a)for a in args],message=p.stdout[-18000:]));print(p.stdout[-4000:],flush=True);p.check_returncode()
        return p.stdout
    def loaded(p):
        with p.open('rb') as s:
            elf=ELFFile(s);return {x.name:[x['sh_addr'],x['sh_size'],hashlib.sha256(x.data()).hexdigest()] for x in elf.iter_sections() if x['sh_flags']&2 and (x['sh_flags']&4 or 'rodata' in x.name)}
    rel=w/'layout-input';sp.run(['clang++',w/'driver.o',lib,ice_lib,*flags,'-Wl,--emit-relocs','-o',rel],check=True)
    orig=loaded(w/'runner');emit=loaded(rel);difference={k:[orig.get(k),emit.get(k)]for k in orig.keys()|emit.keys() if orig.get(k)!=emit.get(k)}
    with rel.open('rb') as stream:
        el=ELFFile(stream);relocs={sec.name:dict(type=sec['sh_type'],flags=sec['sh_flags'],address=sec['sh_addr'],bytes=sec['sh_size']) for sec in el.iter_sections() if sec['sh_type'] in ('SHT_REL','SHT_RELA') and not (sec['sh_flags']&2)}
    assert relocs and all(v['address']==0 for v in relocs.values())
    save('elf-input',dict(nonloaded_relocations=relocs,natural=sha(w/'runner'),relocated_input=sha(rel),sections=emit,changed_executable_or_readonly=difference))
    assert not difference,difference
    tool=w/'layout-tools/llvm-bolt';merge=w/'layout-tools/merge-fdata';rt=w/'layout-tools/libbolt_rt_instr.a'
    from bolt_training import fetch
    train=fetch(r,w);assert len(train)==6
    hold={sha(path)for _,path,_,_ in cases.values()}
    assert not hold.intersection(row['text_sha256']for row in train)
    save('fixtures',dict(training=train,heldout_text_hashes=sorted(hold),heldout_extent_hashes={k:sha(v[2])for k,v in cases.items() if k.endswith('/0')}))
    ins=w/'instrumented';profile=w/'one.fdata';merged=w/'merged.fdata'
    log=invoke(tool,rel,'-instrument','-runtime-instrumentation-lib='+str(rt),'-instrumentation-file='+str(profile),'-o',ins)
    save('instrumentation',dict(log=log[-12000:],binary=sha(ins)))
    def visit(exe,engine,mode,n,path,index,bits):
        return list(map(int,get('setarch',platform.machine(),'-R',exe,engine,str(mode),str(n),path,index,str(bits)).split()))
    profiles=[];manifest=[]
    for t in train:
        path=w/(t['name']+'.text');ix=w/(t['name']+'.ranges');bits=32 if t['arch']=='i386' else 64
        for mode in (0,1,2):
            for engine in (('capstone','private','iced','fast') if mode else ('capstone','private','iced')):
                expected=visit(rel,engine,mode,2,path,ix,bits)[2:]
                got=visit(ins,engine,mode,2,path,ix,bits)[2:]
                assert expected==got and profile.stat().st_size>0,(t['name'],mode,engine)
                out=w/(t['name']+'-'+str(mode)+'-'+engine+'.fdata');profile.rename(out);profiles.append(out)
                manifest.append(dict(input=t['name'],mode=mode,engine=engine,checksum=got,profile=sha(out)))
    with merged.open('wb')as out:sp.run([merge,*profiles],stdout=out,check=True)
    assert merged.stat().st_size>0 and len(manifest)==66
    save('training',dict(rows=manifest,profile_bytes=merged.stat().st_size,profile=sha(merged)))
    for f in profiles+[ins]:f.unlink()
    final=w/'score-layout';opt=invoke(tool,rel,'-data='+str(merged),'-reorder-blocks=ext-tsp','-reorder-functions=cdsort','-dyno-stats','-o',final)
    stats=[row for row in opt.splitlines() if any(p in row for p in ('BOLT-INFO','all functions','instructions executed','hot functions','hot block','hot function'))]
    save('transformation',dict(arguments=['-reorder-blocks=ext-tsp','-reorder-functions=cdsort'],log=stats[-160:],before=emit,after=loaded(final),hash=sha(final),input_hash=sha(rel)))
    assert sha(final)!=sha(rel);merged.unlink()
    shutil.copyfile(rel,w/'score-base')
    for stage in ('base','layout'):shutil.copyfile(w/('score-'+stage),w/('score-'+stage+'-copy'))
    from fixed_program import FixedProgram
    target=FixedProgram(w,'score',save);answers={};times={};checks={}
    for k,(mode,path,index,bits)in cases.items():
        if mode==0:
            a=get(rel,'audit','0','1',path,index,bits);b=get(final,'audit','0','1',path,index,bits);assert a==b
            rows=[list(map(int,z.split()))for z in a.splitlines()];assert all(z[3]==z[4] and z[1]==z[5] for z in rows)
            checks[k]=dict(spans=len(rows),accepted_and_rejected=sum(z[3] for z in rows),hash=hashlib.sha256(a.encode()).hexdigest())
        engines=('capstone','private','iced','fast') if mode else ('capstone','private','iced')
        tags=[(s,c,e) for s in ('base','layout')for c in ('','-copy')for e in engines]
        per_engine={e:visit(rel,e,mode,1,path,index,bits) for e in engines}
        assert len({tuple(v[2:5])for v in per_engine.values()})==1
        n=max(1,math.ceil(6e6/min(v[0]for v in per_engine.values())));expected={e:visit(rel,e,mode,n,path,index,bits)[2:]for e in engines}
        blocks=[];rng=random.Random('independent-code-layout '+k+os.environ['GITHUB_RUN_ID']+platform.machine())
        for _ in range(17):
            rng.shuffle(tags);block={}
            for s,c,e in tags+tags[::-1]:
                v=visit(target.select(s+c),e,mode,n,path,index,bits);assert min(v[:2])>0 and v[2:]==expected[e],(k,s,c,e,v[2:],expected[e])
                x=block.setdefault(s+'/'+e+c,[0,0]);x[0]+=v[0];x[1]+=v[1]
            blocks.append(block)
        answers[k]=expected;times[k]=dict(reps=n,blocks=blocks);save('checksums',answers);save('timing',times)
    assert len(answers)==27 and len(checks)==9
    save('boundary-audit',checks);save('complete',dict(complete=True,isa=platform.machine(),iced=m['iced_revision'],capstone=m['base_commit'],cohorts=9,rows=27))

