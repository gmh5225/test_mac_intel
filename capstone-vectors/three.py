from pathlib import Path
import hashlib,json,math,os,platform,random,shlex,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*a,**kw):sp.run(a,check=True,**kw)
    def get(*a):return sp.check_output(a,text=True).strip()
    spec=rd(r/'source.json');known=rd(r/'known-images.json');img={};counts={};verified={}
    names=('cpython-pe32','libssl3t64-i386','jpeg-avx2-i386','libmvec-amd64','putty-64-0.85')
    data={k:cases[k+'/0'] for k in names if k+'/0' in cases}
    if 'cpython-pe32' not in data:
        import io,struct,zipfile
        ref=rd(r/'extensions.json');raw=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url']]);assert hashlib.sha256(raw).hexdigest()==ref['package']
        q=ref['modules']['python312.dll']
        with zipfile.ZipFile(io.BytesIO(raw)) as zp:member=zp.read('python312.dll')
        assert hashlib.sha256(member).hexdigest()==q['file_sha256'];pe=struct.unpack_from('<I',member,60)[0];n=struct.unpack_from('<H',member,pe+6)[0];beg=pe+24+struct.unpack_from('<H',member,pe+20)[0];ent,=[k for k in range(beg,beg+n*40,40) if member[k:k+8].rstrip(bytes(1))==b'.text'];size,_,_,at=struct.unpack_from('<IIII',member,ent+8);f=w/'whole-python312.text';f.write_bytes(member[at:at+size]);assert sha(f)==q['text_sha256'] and size==q['bytes'];ix=w/'whole-python312.tsv';ix.write_text('0 %d %d'%(size,q['base'])+chr(10));assert ix.read_bytes().splitlines()==[b'0 %d %d'%(size,q['base'])];data['cpython-pe32']=(0,f,ix,'32')
    assert set(data)==set(names),data.keys()
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'controlled-driver.cpp','-o',w/'controlled-driver.o')
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for tag,node in spec.items():
        if node['sha256']!=hashlib.sha256(b'').hexdigest():
            f=r/(tag+'.patch');assert sha(f)==node['sha256'];run('git','-C',base,'apply','--index',f);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==node['tree']
        original=sha(lib);cmd,=[q for q in rd(build/'compile_commands.json') if Path(q['file']).name=='cs.c'];args=shlex.split(cmd['command'])
        settings=rd(build/'compile_commands.json')
        active=sorted(Path(v['file']).name for v in settings if '-DX86_PUBLIC_MIXED_OUTPUT' in v['command'])
        assert active==(['X86DisassemblerDecoder.c','X86PublicOutput.c'] if tag!='base' else []),active
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag!='base':
            run('clang','-O2','-std=c11','-I',base/'include',r/'census.c',lib,'-lm','-o',w/'census')
            coverage={}
            for name,expect in rd(r/'expected-coverage.json').items():
                _,binary,index,bits=data[name];ranges=index.read_text().splitlines();assert len(ranges)==1;_,_,ip=ranges[0].split()
                lines=get(w/'census',bits,binary,ip).splitlines();total,values=lines.pop().split('\t');assert total=='TOTAL'
                good,bad,hits,domain=map(int,values.split());assert [good,bad,domain]==[expect[k] for k in ('valid','rejected','boundaries')]
                if tag=='entry' or name=='libmvec-amd64':assert hits==expect['packed_hits'],(name,hits)
                else:assert hits>expect['packed_hits']+11000,(name,hits)
                assert good+bad-hits==len(lines)
                coverage[name]=dict(valid=good,rejected=bad,hits=hits,misses=len(lines),boundaries=domain)
            save('packed-coverage-'+tag,coverage)
        if tag=='entry':context=objs
        if tag=='records':
            delta=sorted(n for n in set(objs)|set(context) if objs.get(n)!=context.get(n))
            assert delta==['X86BatchScan.c.o'],delta
            save('dispatch-objects',delta)
        import io
        from elftools.elf.elffile import ELFFile
        obj=ELFFile(io.BytesIO(sp.check_output(['ar','p',lib,'X86DisassemblerDecoder.c.o'])))
        sym,=obj.get_section_by_name('.symtab').get_symbol_by_name('cs_disasm_iter')
        raw=obj.get_section(sym['st_shndx']).data()[sym['st_value']:sym['st_value']+sym['st_size']]
        assert len(raw)==sym['st_size']>0
        save('scan-code-'+tag,dict(length=len(raw),sha256=hashlib.sha256(raw).hexdigest()))
        args[args.index('-o')+1]=str(w/'control.o');args[args.index(cmd['file'])]=str(r/'control.c');args+=['-I',str(base)]
        run(*args,cwd=cmd['directory'])
        exe=w/('score-'+tag)
        run('clang++',w/'controlled-driver.o',w/'control.o',lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        from elftools.elf.elffile import ELFFile
        import re
        funcs={}
        with exe.open('rb') as bf:
            ef=ELFFile(bf);syms=ef.get_section_by_name('.symtab')
            for fn in ('scanBatch32','scanBatch64','X86_readPackedScanRecord','decodeUnpackedIteratorScan','cs_disasm_iter'):
                hits=syms.get_symbol_by_name(fn)
                if not hits:continue
                sym,=hits
                dis=get('objdump','--disassemble='+fn,'--no-show-raw-insn',exe)
                calls=re.findall(r'\bcallq?\s+[0-9a-f]+ <([^>]+)>',dis)
                funcs[fn]=dict(size=sym['st_size'],address=sym['st_value'],calls=calls)
        assert {'scanBatch32','scanBatch64'}<=funcs.keys()
        save('native-loops-'+tag,funcs)
        if tag=='records':
            assert 'X86_readPackedScanRecord' in funcs
            assert 'decodeUnpackedIteratorScan' in funcs['cs_disasm_iter']['calls'],funcs['cs_disasm_iter']
            for loop in ('scanBatch32','scanBatch64'):
                assert not {'readFirst32','readFirst64','readVex3Plan','X86_readEvexScanPlan'}.intersection(funcs[loop]['calls']),funcs

        att=w/('att-'+tag);run('clang++',w/'att.o',lib,ice_lib,*flags,'-o',att);shutil.copyfile(att,w/(att.name+'-copy'))
        img[tag]=dict(archive=original,program=sha(exe),att=sha(att));save('images',img)
        if tag in known:assert original==known[tag]['archive']
        for unit in ('detail_option','x86_encoding_accuracy','text_option'):
            target=w/(unit+'-'+tag)
            run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',base/'tests/unit'/(unit+'.c'),lib,'-lm','-o',target)
            run(target)

        so=w/(tag+'.so');run('clang','-shared','-Wl,-Bsymbolic','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
        if tag=='records':
            att_unit,=[q for q in settings if Path(q['file']).name=='X86ATTInstPrinter.c']
            cc=shlex.split(att_unit['command']);assert '-DX86_ATT_UNSIGNED_OUTPUT' in cc
            target=w/'number-stream';run(*cc[:cc.index('-o')],'-I',base,'-DDOLLAR=1',r/'number-stream.c',lib,'-lm','-o',target,cwd=att_unit['directory'])
            probe=json.loads(get(target));assert probe['states']>1000000 and probe['callbacks']>100000,probe
            save('number-stream',probe)
            run('clang++','-std=c++17','-O2','-I',base/'include',r/'callback.cpp','-ldl','-o',w/'observe')
            events=json.loads(get(w/'observe',w/'base.so',so));assert events['cases']==396 and events['callbacks']==542
            save('number-callbacks',events)
        if tag=='entry':
            run('clang++','-O2','-std=c++17','-I',base/'include',r/'probe.cpp','-ldl','-o',w/'probe')
        if tag!='base':
            event={k:get(w/'probe',so,k) for k in ('0','1')}
            assert event=={'0':'72 16912957999018613280','1':'72 17942047521018991392'},event
            save('callbacks-'+tag,event)
        if tag=='records':
            run('c++','-O2','-std=c++17','-I',base/'include',r/'transitions.cpp','-ldl','-o',w/'transitions')
            verified[tag]=int(get(w/'transitions',w/'entry.so',so));assert verified[tag]>0
            run('clang++','-O2','-std=c++17','-I',base/'include',r/'scan-vectors.cpp','-ldl','-o',w/'scan-vectors')
            save('vector-guard',int(get(w/'scan-vectors',w/'entry.so',so)))
            run('clang++','-O2','-std=c++17','-I',base/'include',r/'scan-all-ops.cpp','-ldl','-o',w/'scan-all-ops')
            guard_count=int(get(w/'scan-all-ops',w/'entry.so',so))
            assert guard_count==33030144
            save('scan-guards',dict(cases=guard_count))

        # Count only the tested API's call. The semantic reference follows it.
        core=base/'cs.c';old=core.read_bytes();mark=b'MCInst_InitX86(&mci);';assert old.count(mark)==1
        try:
            core.write_bytes(old.replace(mark,b'extern unsigned long long full_records; ++full_records; '+mark))
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            exe=w/'count';run('clang++','-std=c++17','-O2','-I',base/'include',r/'route-count.cpp',w/'control.o',lib,'-lm','-o',exe)
            rows={}
            for name in ('cpython-pe32','libssl3t64-i386'):
                _,f,idx,bits=data[name];assert int(bits)==32
                for mode in (1,2):
                    for eng in ('public','private'):
                        vals=list(map(int,get(exe,f,idx,str(mode),eng).split()))
                        assert len(vals)==7 and vals[0]>0 and vals[1]>0 and vals[-1]==0,(tag,name,mode,eng,vals)
                        rows[name+'/'+str(mode)+'/'+eng]=vals
                    a,b=[rows[name+'/'+str(mode)+'/'+e] for e in ('public','private')]
                    assert a[:4]==b[:4]
                    if tag=='records':assert a[4]==b[4]<counts['base'][name+'/'+str(mode)+'/public'][4]
            counts[tag]=rows;save('counts',counts)
        finally:
            run('git','-C',base,'checkout-index','--force','--index','--','cs.c')
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            assert sha(lib)==original
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'compare.cpp','-ldl','-o',w/'cache-views')
    comparisons={}
    for name,row in [('putty-32-0.85',cases['putty-32-0.85/0']),('cpython-pe32',data['cpython-pe32']),('libmvec-amd64',data['libmvec-amd64'])]:
        _,blob,index,bits=row
        lines=index.read_text().splitlines();assert len(lines)==1;start,length,ip=map(int,lines[0].split())
        assert start==0 and length==blob.stat().st_size
        for tag in ('entry','records'):
            for opt in (0,1,2,4,5):
                val=list(map(int,get(w/'cache-views',w/'base.so',w/(tag+'.so'),blob,bits,str(opt),str(ip)).split()))
                assert val[0]==length and val[1]>0
                comparisons[f'{name}/{tag}/{opt}']=val;save('real-cache-views',comparisons)
    isa=platform.machine();os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});fixed=FixedProgram(w,'score',save);timings={}
    for key,(_,f,idx,bits) in data.items():
        for mode in (0,1,2):
            labels=[(tag,eng,copy) for tag in ('base','entry','records') for eng in ('capstone','private','iced','fast') if eng!='fast' or mode for copy in ('','-copy')]
            def pick(t,n):
                tag,eng,copy=t;v=list(map(int,get('setarch',isa,'-R',fixed.select(tag+copy),eng,str(mode),str(n),f,idx,str(bits)).split()));assert len(v)==6 and min(v[:2])>0;return v
            first={t:pick(t,1) for t in labels};domain=first[labels[0]][2:5];assert all(v[2:5]==domain for v in first.values()),(key,mode,domain)
            reps=max(1,math.ceil(5e6/min(v[0] for v in first.values())));truth={t:pick(t,reps)[2:] for t in labels}
            for t,q in truth.items():
                assert q==truth[('entry',t[1],'')] and (t[1]!='generic' or q==truth[('entry','capstone','')])
            blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key+str(mode))
            for _ in range(15):
                rng.shuffle(labels);z={}
                for t in labels+labels[::-1]:
                    v=pick(t,reps);assert v[2:]==truth[t];slot=z.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);slot[0]+=v[0];slot[1]+=v[1]
                blocks.append(z)
            timings[key+'/'+str(mode)]=dict(reps=reps,blocks=blocks);save('timings',timings)
    fixed=FixedProgram(w,'att',save);att_times={}
    for name,row in [('putty-32-0.85',cases['putty-32-0.85/0']),('jpeg-avx2-i386',cases['jpeg-avx2-i386/0']),('cpython-pe32',data['cpython-pe32']),('libmvec-amd64',data['libmvec-amd64'])]:
        _,f,idx,bits=row
        for mode in (1,2):
            labels=[(tag,eng,copy) for tag in spec for eng in ('private','capstone') for copy in ('','-copy')]
            def pick(t,n):
                tag,eng,copy=t;return list(map(int,get('setarch',isa,'-R',fixed.select(tag+copy),eng,str(mode),str(n),f,idx,str(bits)).split()))
            first={t:pick(t,1) for t in labels};assert len({tuple(x[2:]) for x in first.values()})==1
            reps=max(1,math.ceil(6e6/min(x[0] for x in first.values())));want=pick(labels[0],reps)[2:];blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+name+str(mode))
            for _ in range(15):
                rng.shuffle(labels);block={}
                for t in labels+labels[::-1]:
                    x=pick(t,reps);assert x[2:]==want;k=block.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);k[0]+=x[0];k[1]+=x[1]
                blocks.append(block)
            att_times[name+'/'+str(mode)]=dict(blocks=blocks,reps=reps);save('att-timings',att_times)
    save('complete',dict(complete=True,source=spec,images=img,transitions=verified,workloads=len(timings),iced=m['iced_revision']))

