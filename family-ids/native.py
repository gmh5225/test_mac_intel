from pathlib import Path
from io import BytesIO
import hashlib,math,json,os,platform,random,re,shutil,subprocess as sp,sys,tarfile,tempfile
from elftools.elf.elffile import ELFFile
from fixed_image import FixedImage
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
rd=lambda f:json.loads(f.read_bytes());digest=lambda b:hashlib.sha256(b).hexdigest()
def save(k,z):
    t=ev/(k+'.tmp');t.write_text(json.dumps(z,indent=1)+'\n');t.replace(ev/(k+'.json'))
def run(*args,**kw):sp.run(args,check=True,**kw)
def get(*args,**kw):return sp.check_output(args,text=True,**kw).strip()
q=rd(r/'source.json');meta=rd(r/'samples.json');mac=platform.system()=='Darwin';isa=platform.machine();os.environ['ZERO_AR_DATE']='1'
w=Path(tempfile.mkdtemp());panels={};images={};coverage={};checks={};compiled={};fixtures={}
def register(name,rows,mode):
    data=b''.join(rows);off=0;lines=[]
    for row in rows:
        lines.append(f'{off} {len(row)} {off}');off+=len(row)
    (w/(name+'.text')).write_bytes(data);(w/(name+'.ranges')).write_text('\n'.join(lines)+'\n')
    fixtures[name]=dict(mode=mode,bytes=off,extents=len(rows),text=digest(data))
try:
    assert get('git','-C',src,'rev-parse','HEAD')==q['parent'] and digest((r/'candidate.patch').read_bytes())==q['sha256']
    import programs
    big=programs.samples(w,rd(r/'bpfeb-samples.json'))
    pkg=w/'examples.tgz';run('curl','--retry','3','--fail','--silent','--show-error','--location','--max-time','100',meta['url'],'-o',pkg)
    assert digest(pkg.read_bytes())==meta['sha256']
    with tarfile.open(pkg) as tar:
        for name,m in meta['programs'].items():
            data=tar.extractfile(m['member']).read();assert digest(data)==m['sha256']
            elf=ELFFile(BytesIO(data));assert elf['e_machine']=='EM_BPF' and elf.little_endian
            rows=[(s.name,s.data())for s in elf.iter_sections() if s['sh_type']=='SHT_PROGBITS' and s['sh_flags'] & 4 and s['sh_size']]
            assert [dict(name=k,sha256=digest(v),bytes=len(v))for k,v in rows]==m['sections']
            register(name,[v for _,v in rows],1)
    pkg.unlink()
    for path in sorted((src/'tests/MC/BPF').glob('*.yaml')):
        raw=path.read_text();rows=[bytes(int(v.strip(),0) for v in z.split(',') if v.strip())for z in re.findall(r'bytes:\s*\[([^\]]*)\]',raw)]
        assert rows and len(rows)==raw.count('bytes:')
        register(path.stem,rows,(1 if path.stem.startswith('extended')else 0)|(2 if path.stem.endswith('-be')else 0))
    for cfg in range(4):
        rows=[]
        for opcode in range(256):
            for reg in (0x01,0xa0,0x9a,0xff):
                code=bytes((opcode,reg,0x02,0x00,0x11,0,0,0,0,0,0,0,0x22,0,0,0))
                rows.append(code[:8]);rows.append(code[:(opcode%15)+1])
                if opcode==0x18:rows.extend(code[:n]for n in range(8,17))
        register('operand-boundaries-'+str(cfg),rows,cfg)
    assert len(fixtures)==12
    packet_ops={}
    for name in meta['programs']:
        f=(w/(name+'.text')).read_bytes();slots=0;changed=0;bad_width=0
        for line in (w/(name+'.ranges')).read_text().splitlines():
            at,length,ip=map(int,line.split());end=at+length
            while at<end:
                op=f[at];slots+=1
                changed+=int(op in (0x40,0x48,0x50) and bool(int.from_bytes(f[at+4:at+8],'little')))
                bad_width+=int(op in (0x38,0x58));at+=16 if op==0x18 else 8
            assert at==end
        packet_ops[name]=dict(instructions=slots,nonzero_index=changed,reserved=bad_width)
    save('real-packet-opcodes',packet_ops)
    project=w/'project';(project/'third_party').mkdir(parents=True);(project/'third_party/capstone').symlink_to(src);(project/'cmake').mkdir()
    shutil.copyfile(r/'consumer.cmake',project/'CMakeLists.txt');shutil.copyfile(r/'options.cmake',project/'cmake/NeverDCapstoneCompilerOptions.inc')
    if not mac:os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for profile in ('release','debug','diet','mixed','consumer'):
        b=w/'build';compiled[profile]={};checks[profile]={}
        for tag in ('base','fixed'):
            os.environ['BPF_MOVE_STAGE']=tag
            run('git','-C',src,'restore','--source','HEAD','--staged','--worktree','--','.')
            if tag=='fixed':
                run('git','-C',src,'apply','--index',r/'candidate.patch');assert get('git','-C',src,'write-tree')==q['tree']
            cfg=['cmake','-G','Ninja','-S',project if profile=='consumer' else src,'-B',b,'-DCMAKE_BUILD_TYPE='+('Debug' if profile=='debug'else'Release'),'-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
            if mac:cfg+=['-DCAPSTONE_BUILD_MACOS_THIN=ON']
            if profile!='consumer':
                cfg+=['-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BPF_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_DIET='+('ON'if profile=='diet'else'OFF')]
                if profile=='mixed':cfg+=['-DCAPSTONE_MIPS_SUPPORT=ON']
            run(*cfg);targets=['capstone_static']+([]if profile=='consumer'else['capstone_shared','utils'])
            run('cmake','--build',b,'--target',*targets,'--parallel','4');lib,=b.rglob('libcapstone.a')
            if profile in ('release','consumer'):
                exe=w/'timed';run('c++','-O3','-std=c++17','-I',src/'include',r/'time.cpp',lib,*([]if mac else['-no-pie']),'-o',exe)
                objs={str(f.relative_to(b)):digest(f.read_bytes()) for f in b.rglob('*.c.o')}
                compiled[profile][tag]=dict(objects=objs,archive=digest(lib.read_bytes()),driver=digest(exe.read_bytes()))
                if profile=='release':images[tag]=exe.read_bytes()
            if profile=='consumer':
                assert all('/arch/BPF/' not in c['file']for c in rd(b/'compile_commands.json'));shutil.rmtree(b);continue
            so,=[f for f in b.glob('libcapstone*.dylib'if mac else'libcapstone.so.*')if not f.is_symlink()]
            test=get('ctest','--test-dir',b,'-R','^unit_utils$','--no-tests=error','--output-on-failure')
            assert '100% tests passed' in test;checks[profile][tag]=test
            for link,image in [('static',lib),('shared',so)]:
                env=dict(os.environ);env['DYLD_LIBRARY_PATH'if mac else'LD_LIBRARY_PATH']=str(image.parent)
                for name in ('names','capture'):
                    run('cc','-std=c11','-O2','-I',src/'include',r/(name+'.c'),image,'-o',w/name)
                assert get(w/'names',env=env)=='OK'
                run('cc','-std=c11','-O2','-I',src/'include',r/'bpf_decoder.c',image,'-o',w/'allocation-check')
                rc=sp.run([w/'allocation-check'],env=env).returncode
                assert rc==0
                run('cc','-std=c11','-O2','-I',src/'include',r/'endian.c',image,'-o',w/'endian')
                run('cc','-std=c11','-O2','-I',src/'include',r/'packet.c',image,'-o',w/'packet')
                nums=list(map(int,get(w/'packet',tag,env=env).split()));assert nums==[62784,0 if profile=='diet' else 2376,0 if profile=='diet' else 1188,4224],nums
                save('packet-'+profile+'-'+link+'-'+tag,nums)
                repaired={};domain={}
                for opt in range(4):
                    if profile=='release':
                        nums=list(map(int,get(w/'endian',tag,str(opt),env=env).split()))
                        assert nums[0]==198400 and nums[2:]==[0,0,0,0]
                        domain[str(opt)]=nums
                    for key in big['programs']:
                        nums=list(map(int,get(w/'endian',tag,str(opt),w/(key+'.be'),w/(key+'.spans'),env=env).split()))
                        assert nums[1]>0 and len(nums)==6 and (tag=='base' or nums[2]==0)
                        repaired[key+'/'+str(opt)]=nums
                save('endian-'+profile+'-'+link+'-'+tag,dict(coverage=repaired,domain=domain))
                trial={}
                for name,f in fixtures.items():
                    for opt in range(4):
                        target=w/'output.bin';counts=list(map(int,get(w/'capture',str(f['mode']),str(opt),w/(name+'.text'),w/(name+'.ranges'),target,env=env).split()))
                        assert counts[0]>0 and len(counts)==2
                        trial[name+'/'+str(opt)]=[counts,digest(target.read_bytes())];target.unlink()
                if (previous:=coverage.get(profile)) is None:coverage[profile]=trial
                else:assert trial==previous,[(k,v,previous[k])for k,v in trial.items()if v!=previous[k]][:5]
            if profile=='release':
                stream=src/'SStream.c';original=stream.read_bytes()
                signature=b'void SStream_concat(SStream *ss, const char *fmt, ...)\n{'
                assert original.count(signature)==1
                stream.write_bytes(original.replace(signature,b'unsigned long long bpf_stream_format_calls;\n'+signature+b'\n\t++bpf_stream_format_calls;'))
                run('cmake','--build',b,'--target','capstone_static','--parallel','4')
                run('cc','-std=c11','-O2','-I',src/'include',r/'count.c',lib,'-o',w/'trace')
                evidence={}
                for name in meta['programs']:
                    for opt in (0,1,2,3):
                        k=name+'/'+str(opt);target=w/'counts.bin'
                        fields=list(map(int,get(w/'trace','1',str(opt),w/(name+'.text'),w/(name+'.ranges'),target).split()))
                        assert len(fields)==3 and [fields[:2],digest(target.read_bytes())]==coverage[profile][k]
                        evidence[k]=fields;target.unlink()
                save('format-calls-'+tag,evidence);stream.write_bytes(original)
        if profile!='consumer':shutil.rmtree(b)
        save('coverage',coverage);save('builds',compiled);save('checks',checks)
    assert compiled['consumer']['base']==compiled['consumer']['fixed']
    stock=compiled['release']['base']['objects'];candidate=compiled['release']['fixed']['objects']
    assert {Path(f).name for f in stock if stock[f]!=candidate[f]} <= {'BPFDisassembler.c.o','BPFInstPrinter.c.o','BPFMapping.c.o'} and any(stock[f]!=candidate[f] for f in stock)
    image=FixedImage(w/'same-file',{'base':images['base'],'candidate':images['fixed']},True)
    for name in meta['programs']:
        for mode in range(4):
            key=name+'/'+str(mode)
            def take(tag,n):
                image.select(tag);return list(map(int,get(*([]if mac else['setarch',isa,'-R']),image.path,'112',str(mode),w/(name+'.text'),'0',str(n),w/(name+'.ranges')).split()))
            warm=take('base',1);correct=take('candidate',1);assert warm[2]==correct[2]
            reps=max(1,math.ceil(14e6/warm[0]));rng=random.Random(key);cycles=[];tags=['base','candidate','copy','repeat']
            for _ in range(17):
                rng.shuffle(tags);pair={k:[]for k in tags}
                for t in tags+tags[::-1]:
                    z=take(t,reps);assert z[2]==(warm[2] if t in ('base','copy') else correct[2]) and min(z[:2])>0;pair[t].append(z[:2])
                cycles.append({k:[sum(d[i]for d in v)for i in (0,1)]for k,v in pair.items()})
            panels[key]=dict(reps=reps,work=warm[2],corrected_work=correct[2],cycles=cycles);save('times',panels)
    save('complete',dict(source=q,isa=isa,system=platform.system(),compiler=get('cc','--version').splitlines()[0],fixtures=fixtures,samples=meta,image=image.receipt(),consumer=rd(r/'consumer.json')))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
