from pathlib import Path
import hashlib,io,json,math,os,platform,random,shlex,shutil,subprocess as sp,tempfile
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
r=Path(__file__).resolve().parent;root=r.parent;s=root/'source';e=root/'evidence';e.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes())
q=rd(r/'extension.json')
def get(*a,**kw):return sp.check_output([str(x)for x in a],text=True,**kw)
def go(*a,**kw):sp.run([str(x)for x in a],check=True,**kw)
def save(name,z):
 out=e/(name+'.json');tmp=out.with_suffix('.tmp');tmp.write_text(json.dumps(z,indent=2)+'\n');tmp.replace(out)
def digest(x):return hashlib.sha256(x).hexdigest()
def select(tag):
 go('git','-C',s,'restore','--source=HEAD','--staged','--worktree','--','.')
 if tag!='stock':
  spec=rd(r/(tag+'.json'));patch=r/(tag+'.patch')
  assert digest(patch.read_bytes())==spec['increment_sha256'] and spec['patch_base']==rd(r/'stock.json')['commit'];go('git','-C',s,'apply','--index',patch);assert get('git','-C',s,'write-tree').strip()==spec['tree']
w=Path(tempfile.mkdtemp());isa=platform.machine();images={};guards={};raw={};timing={};corpus={}
try:
 assert get('git','-C',s,'rev-parse','HEAD').strip()==rd(r/'stock.json')['commit']
 for row in rd(r/'training.json'):
  name=row['arch'];config={'arm64':('aarch64','EM_AARCH64'),'ppc64el':('ppc64el','EM_PPC64'),'riscv64':('riscv64','EM_RISCV')}.get(name)
  if name!='ppc64el':continue
  arch,machine=config;p=w/(name+'.deb');go('curl','--retry','3','--max-time','120','-fsSL',row['url'],'-o',p);assert digest(p.read_bytes())==row['package_sha256']
  for cmd in ('ls','cp','sort','wc','cat','du','head','mkdir'):
   orig=deb_binary(p,cmd);elf=ELFFile(io.BytesIO(orig));assert elf.little_endian and elf.elfclass==64 and elf['e_machine']==machine
   sec=elf.get_section_by_name('.text');data=sec.data();k=arch+'-'+cmd;(w/(k+'.text')).write_bytes(data)
   corpus[k]=dict(arch=arch,source=row['url'],package=row['package_sha256'],binary=digest(orig),text=digest(data),bytes=len(data),address=sec['sh_addr'])
  p.unlink()
 assert len(corpus)==8;save('programs',corpus)
 # Every BI, BO, displacement boundary, relative/absolute/link choice, and XL branch hint.
 words=[(16<<26)|(bo<<21)|(bi<<16)|(bd<<2)|(aa<<1)|lk for bo in range(32)for bi in range(32)for bd in (0,0x1fff,0x2000,0x3fff)for aa in range(2)for lk in range(2)]
 words +=[(19<<26)|(bo<<21)|(bi<<16)|(bh<<11)|(xo<<1)|lk for bo in range(32)for bi in range(32)for bh in range(4)for xo in (16,528,560)for lk in range(2)]
 assert len(words)==len(set(words))==40960
 for endian in ('little','big'):(w/('domain-'+endian+'.text')).write_bytes(b''.join(x.to_bytes(4,endian)for x in words))
 go('clang++','-O3','-std=c++17','-I',s/'include','-c',r/'split-timing.cpp','-o',w/'driver.o')
 go('clang++','-O2','-std=c++17','-I',s/'include',r/'split-records.cpp','-ldl','-o',w/'records');(w/'counters.c').write_text('unsigned long long stream_census[9];\n')
 for arch,flags in [('ppc',['PPC']),('mixed',['AARCH64','ARM','PPC','MIPS','RISCV','X86'])]:
  b=w/arch;images[arch]={};guards[arch]={}
  for tag in ('stock', 'single', 'extension'):
   select(tag)
   if tag=='stock':
    go('cmake','-G','Ninja','-S',s,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',*['-DCAPSTONE_'+x+'_SUPPORT=ON' for x in flags])
   go('cmake','--build',b,'--parallel','4','--target','capstone_static');lib,=b.rglob('libcapstone.a')
   exe=b/'program';go('clang++',w/'driver.o',lib,'-lm','-o',exe);shutil.copy2(exe,b/tag)
   objs={f.relative_to(b).as_posix():digest(f.read_bytes())for f in b.rglob('*.c.o')}
   images[arch][tag]=dict(archive=digest(lib.read_bytes()),exe=digest(exe.read_bytes()),objects=objs)
   go('clang','-shared','-fPIC',w/'counters.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',b/(tag+'.so'))
  imgs=images[arch]
  changes={t:[Path(k).name for k,v in imgs['stock']['objects'].items()if v!=imgs[t]['objects'][k]]for t in ('single','extension')}
  assert all(set(a)<={'PPCInstPrinter.c.o','PPCMapping.c.o','PPCDisassembler.c.o'}for a in changes.values()),changes
  save('changed-'+arch,changes)
  datasets=[(k,'ppc64el',w/(k+'.text'),v['address'])for k,v in corpus.items()]
  datasets += [('domain-'+k,k,w/('domain-'+('big'if k.endswith('be')else'little')+'.text'),0x7ffffffe0000)for k in ('ppc32el','ppc64el','ppc32be','ppc64be')]
  for case,mode,path,addr in datasets:
   for view in range(4):
    for tag in ('single','extension'):
     z=list(map(int,get(w/'records',b/'stock.so',b/(tag+'.so'),path,mode,addr,view).split()))
     assert len(z)==11 and z[0]>0 and not any(z[2:]),(case,mode,view,z)
     if case.startswith('domain-'):assert sum(z[:2])==40960
     raw[arch+'/'+tag+'/'+case+'/'+str(view)]=z[:2]
  # Keep operation counters out of all timed programs.
  mp=s/'arch/PowerPC/PPCDisassembler.c';calls={}
  markers=('readBytes32(MI, Bytes)','readBytes32(MI, Bytes + 4)')
  for stage in ('stock','extension'):
   select(stage);orig=mp.read_text();pos=orig.index('DecodeStatus getInstruction(');head,body=orig[:pos],orig[pos:]
   head+='extern unsigned long long stream_census[9];\n'
   for i,marker in enumerate(markers):
    assert marker in body
    body=body.replace(marker,'(stream_census['+str(i)+']++, '+marker+')')
   for i,table in enumerate(('DecoderTable64','DecoderTableQPX32','DecoderTableSPE32','DecoderTablePS32'),2):
    marker='DecodeStatus result = decodeInstruction_4('+table+','
    assert body.count(marker)==1
    body=body.replace(marker,'++stream_census['+str(i)+'];\n\t\t'+marker)
   mp.write_text(head+body);go('cmake','--build',b,'--parallel','4','--target','capstone_static')
   go('clang','-shared','-fPIC',w/'counters.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',b/'traced.so');mp.write_text(orig)
   for case,mode,path,addr in datasets:
    z=list(map(int,get(w/'records',b/'stock.so',b/'traced.so',path,mode,addr,1).split()))
    assert z[:2]==raw[arch+'/extension/'+case+'/1'] and z[2]>=z[0] and z[3]==z[4] and not any(z[8:]),(stage,case,z)
    calls.setdefault(case,{})[stage]=z[2:8]
  assert all(all(a<=b for a,b in zip(z['extension'],z['stock'])) for z in calls.values())
  save('calls-'+arch,calls)
 save('images',images);save('record-counts',raw);assert len(raw)==192
 os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
 for arch in ('ppc','mixed'):
  b=w/arch;bytesets={t:(b/t).read_bytes()for t in ('stock', 'single', 'extension')};length=max(map(len,bytesets.values()));bytesets={k:v.ljust(length,b'\0')for k,v in bytesets.items()};offsets=[i for i in range(0,length,4096) if len({v[i:i+4096] for v in bytesets.values()})>1]
  path=b/'timed';path.write_bytes(bytesets['stock']);path.chmod(0o755);inode=path.stat().st_ino;seen=set()
  def visit(tag,k,mode,n):
   actual=tag.partition('+')[0];image=bytesets[actual]
   with path.open('r+b',buffering=0) as f:
    for i in offsets:f.seek(i);assert f.write(image[i:i+4096])==len(image[i:i+4096])
   assert path.stat().st_ino==inode
   if tag not in seen:assert digest(path.read_bytes())==digest(image);seen.add(tag)
   return list(map(int,get('setarch',isa,'-R',path,'ppc64el',w/(k+'.text'),mode,n,corpus[k]['address']).split()))
  for k,v in corpus.items():
   assert v['arch']=='ppc64el'
   for mode in (0,1,2):
    key=arch+'/'+k+'/'+str(mode);n=max(1,math.ceil(18e6/visit('stock',k,mode,1)[0]));expect=visit('stock',k,mode,n)[2:];assert expect[0]>0
    rng=random.Random('dedicated-alias/'+key);labels=[a+b for a in ['single','extension','stock']for b in ('','+copy')];rows=[]
    for _ in range(17):
     rng.shuffle(labels);pairs={}
     for tag in labels+labels[::-1]:
      z=visit(tag,k,mode,n);assert z[2:]==expect;a=pairs.setdefault(tag,[0,0]);a[0]+=z[0];a[1]+=z[1]
     rows.append(pairs)
    timing[key]=dict(reps=n,checks=expect,cycles=rows);save('timings',timing)
  assert len(seen)==6
 assert len(timing)==48;save('complete',dict(complete=True,source=q,host=isa))
finally:
 n=sum(f.stat().st_size for f in w.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

