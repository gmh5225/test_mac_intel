from pathlib import Path
import hashlib,json,os,platform,shutil,struct,subprocess as sp,tarfile,tempfile
r=Path(__file__).resolve().parent;s=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True);w=Path(tempfile.mkdtemp());profile=os.environ['SCAN_PROFILE'];win=os.name=='nt'
rd=lambda p:json.loads(p.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
def get(*args,**kw):return sp.check_output(args,text=True,**kw).strip()
def run(*args):sp.run(args,check=True)
def save(k,v):(ev/(k+'.json')).write_text(json.dumps(v,indent=1)+'\n')
try:
    q=rd(r/'source.json');samples=rd(r/'samples.json');assert get('git','-C',s,'rev-parse','HEAD')==q['parent']
    import programs,re
    big=programs.samples(w,rd(r/'bpfeb-samples.json'));endian={};mc={}
    p=w/'examples.tgz';run('curl','-fsSL','--retry','3','--max-time','90',samples['url'],'-o',p);assert sha(p.read_bytes())==samples['sha256']
    with tarfile.open(p) as tar:
        for name,z in samples['programs'].items():
            data=tar.extractfile(z['member']).read();assert sha(data)==z['sha256']and data[:6]==b'\x7fELF\x02\x01' and struct.unpack_from('<H',data,18)[0]==247
            off=struct.unpack_from('<Q',data,40)[0];entry,count,idx=struct.unpack_from('<HHH',data,58);assert entry==64
            secs=[struct.unpack_from('<IIQQQQIIQQ',data,off+i*entry)for i in range(count)]
            strs=secs[idx];names=data[strs[4]:strs[4]+strs[5]];rows=[];text=bytearray();spans=[]
            for key,typ,flags,addr,pos,size,*rest in secs:
                if typ!=1 or not flags&4 or not size:continue
                v=data[pos:pos+size];label=names[key:names.index(b'\0',key)].decode()
                rows.append(dict(name=label,bytes=len(v),sha256=sha(v)));spans.append(f'{len(text)} {len(v)} {len(text)}');text+=v
            assert rows==z['sections'];(w/(name+'.text')).write_bytes(text);(w/(name+'.ranges')).write_text('\n'.join(spans)+'\n')
    p.unlink();pr=w/'project';pr.mkdir();b=w/'build'
    lines=['cmake_minimum_required(VERSION 3.22)','project(BPFRecords LANGUAGES C)','enable_testing()',f'add_subdirectory("{s.as_posix()}" capstone)']
    for link in ('static','shared'):
        for name in ('names','capture','endian','fixture','packet'):
            lines.extend([f'add_executable({name}_{link} "{(r/(name+".c")).as_posix()}")',f'target_link_libraries({name}_{link} PRIVATE capstone_{link})'])
    (pr/'CMakeLists.txt').write_text('\n'.join(lines)+'\n')
    cfg=['cmake','-G','Ninja','-S',pr,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BPF_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_DIET='+('ON' if profile=='diet' else 'OFF')]
    if win:cfg+=['-DCMAKE_C_COMPILER=cl','-DCMAKE_CXX_COMPILER=cl','-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded','-DCAPSTONE_BUILD_STATIC_MSVC_RUNTIME=ON']
    if platform.system()=='Linux':cfg+=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++','-DCAPSTONE_MIPS_SUPPORT=ON']
    results={};tests={}
    for tag in ('base','fixed'):
        os.environ['BPF_MOVE_STAGE']=tag
        if tag=='fixed':
            patch=w/'source.patch';patch.write_bytes(sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/candidate.patch']));assert sha(patch.read_bytes())==q['sha256']
            run('git','-C',s,'apply','--index',patch);assert get('git','-C',s,'write-tree')==q['tree']
        run(*cfg);run('cmake','--build',b,'--parallel','4','--target','utils','capture_static','capture_shared','names_static','names_shared','endian_static','endian_shared','fixture_static','fixture_shared','packet_static','packet_shared')
        if tag=='fixed':run('cmake','--build',b,'--target','bpf_decoder','--parallel','4')
        tests[tag]=get('ctest','--test-dir',b,'-R',('^unit_(utils|bpf_decoder)$' if tag=='fixed' else '^unit_utils$'),'--no-tests=error','--output-on-failure');assert '100% tests passed'in tests[tag]
        env=dict(os.environ)
        if win:
            dll,=[p for p in b.rglob('*.dll') if 'capstone'in p.name.lower()];env['PATH']=str(dll.parent)+os.pathsep+env['PATH']
        for link in ('static','shared'):
            exe=lambda name:next(p for p in b.rglob(name+'_'+link+('.exe'if win else''))if p.is_file())
            assert get(exe('names'),env=env)=='OK'
            eb={};matches=0
            trial=list(map(int,get(exe('packet'),tag,env=env).split()));assert trial==[62784,0 if profile=='diet' else 2376,0 if profile=='diet' else 1188,4224],trial
            save('packet-'+tag+'-'+link,trial)
            for key in big['programs']:
                for opt in range(4):
                    z=list(map(int,get(exe('endian'),tag,str(opt),w/(key+'.be'),w/(key+'.spans'),env=env).split()))
                    assert len(z)==6 and z[1]>0 and (tag=='base' or z[2]==0);eb[key+'/'+str(opt)]=z
            endian[tag+'/'+link]=eb
            if profile!='diet':
                for be in (0,1):
                    f=s/('tests/MC/BPF/extended-be.yaml' if be else 'tests/MC/BPF/extended-all.yaml');raw=f.read_text()
                    cases=re.findall(r'bytes:\s*\[([^\]]+)\].*?asm_text:\s*"([^"]+)"',raw,re.S)
                    assert len(cases)==raw.count('asm_text:') and (not be or len(cases)==15)
                    for data,want in cases:
                        if not be and not want.startswith(('ldindw ','ldindh ','ldindb ')):continue
                        code=bytes(int(byte.strip(),0)for byte in data.split(',')).hex()
                        get(exe('fixture'),code,want,str(be),env=env);matches+=1
            mc[tag+'/'+link]=matches
            rows={}
            for name in samples['programs']:
                for opt in range(4):
                    f=w/'records.bin';counts=list(map(int,get(exe('capture'),'1',str(opt),w/(name+'.text'),w/(name+'.ranges'),f,env=env).split()));assert counts[0]>0 and len(counts)==2
                    rows[name+'/'+str(opt)]=[counts,sha(f.read_bytes())];f.unlink()
            results[tag+'/'+link]=rows
            assert rows==results['base/static'],[(n,v,results['base/static'][n])for n,v in rows.items()if v!=results['base/static'][n]][:4]
    save('complete',dict(complete=True,source=q,profile=profile,system=platform.platform(),endian=endian,mc=mc,rows=results,tests=tests))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))
