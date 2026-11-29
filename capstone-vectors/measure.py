from pathlib import Path
import hashlib,io,json,math,os,platform,random,shlex,shutil,subprocess as sp,tempfile
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
r=Path(__file__).resolve().parent;root=r.parent;s=root/'source';e=root/'evidence';e.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes())
q=rd(r/'split-candidate.json')
def get(*a,**kw):return sp.check_output([str(x)for x in a],text=True,**kw)
def go(*a,**kw):sp.run([str(x)for x in a],check=True,**kw)
def save(name,z):
 out=e/(name+'.json');tmp=out.with_suffix('.tmp');tmp.write_text(json.dumps(z,indent=2)+'\n');tmp.replace(out)
def digest(x):return hashlib.sha256(x).hexdigest()
def select(tag):
 go('git','-C',s,'restore','--source=HEAD','--staged','--worktree','--','.')
 for spec_name in ['foundation']+({'stock':[],'view':['split-candidate'],'reference':['broad']}[tag]):
  spec=rd(r/(spec_name+'.json'));patch=r/(spec_name+'.patch')
  assert digest(patch.read_bytes())==spec['sha256'];go('git','-C',s,'apply','--index',patch);assert get('git','-C',s,'write-tree').strip()==spec['tree']
w=Path(tempfile.mkdtemp());isa=platform.machine();images={};guards={};raw={};timing={};corpus={}
try:
 assert get('git','-C',s,'rev-parse','HEAD').strip()==rd(r/'foundation.json')['parent']
 for row in rd(r/'training.json'):
  name=row['arch'];config={'arm64':('aarch64','EM_AARCH64'),'ppc64el':('ppc64el','EM_PPC64'),'riscv64':('riscv64','EM_RISCV')}.get(name)
  if not config:continue
  arch,machine=config;p=w/(name+'.deb');go('curl','--retry','3','--max-time','120','-fsSL',row['url'],'-o',p);assert digest(p.read_bytes())==row['package_sha256']
  for cmd in ('ls','cp','sort','wc'):
   orig=deb_binary(p,cmd);elf=ELFFile(io.BytesIO(orig));assert elf.little_endian and elf.elfclass==64 and elf['e_machine']==machine
   sec=elf.get_section_by_name('.text');data=sec.data();k=arch+'-'+cmd;(w/(k+'.text')).write_bytes(data)
   corpus[k]=dict(arch=arch,source=row['url'],package=row['package_sha256'],binary=digest(orig),text=digest(data),bytes=len(data),address=sec['sh_addr'])
  p.unlink()
 assert len(corpus)==12;save('programs',corpus)
 go('clang++','-O3','-std=c++17','-I',s/'include','-c',r/'split-timing.cpp','-o',w/'driver.o')
 go('clang++','-O2','-std=c++17','-I',s/'include',r/'split-records.cpp','-ldl','-o',w/'records');(w/'counters.c').write_text('unsigned long long stream_census[9];\n')
 for arch,flags in [('aarch64',['AARCH64']),('ppc64el',['PPC']),('riscv64',['RISCV']),('mixed',['AARCH64','ARM','PPC','MIPS','RISCV','X86'])]:
  b=w/arch;images[arch]={};guards[arch]={}
  for tag in ('stock','reference','view'):
   select(tag)
   if tag=='stock':
    go('cmake','-G','Ninja','-S',s,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',*['-DCAPSTONE_'+x+'_SUPPORT=ON' for x in flags])
   go('cmake','--build',b,'--parallel','4','--target','capstone_static');lib,=b.rglob('libcapstone.a')
   exe=b/'program';go('clang++',w/'driver.o',lib,'-lm','-o',exe);shutil.copy2(exe,b/tag)
   objs={f.relative_to(b).as_posix():digest(f.read_bytes())for f in b.rglob('*.c.o')}
   images[arch][tag]=dict(archive=digest(lib.read_bytes()),exe=digest(exe.read_bytes()),objects=objs)
   if arch=='mixed':continue
   go('clang','-shared','-fPIC',w/'counters.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',b/(tag+'.so'))
   row=next(v for v in rd(b/'compile_commands.json')if Path(v['file']).name=='cs.c');args=shlex.split(row['command']);args=args[:args.index('-o')]
   go(*args,'-I',s,'-I',r,r/'stream-check.c',lib,'-lm','-o',b/'guard',cwd=row['directory']);guards[arch][tag]=int(get(b/'guard'));assert guards[arch][tag]==299520
  first,second=images[arch]['stock'],images[arch]['view'];diff=[a for a,bv in first['objects'].items()if second['objects'][a]!=bv]
  eligible=arch=='ppc64el' or (arch=='riscv64' and isa=='aarch64')
  assert second==images[arch]['reference' if eligible else 'stock'],(arch,isa,diff)
  if arch=='mixed':
   assert first==second,(arch,diff,first['archive'],second['archive'])
   continue
  assert [Path(a).name for a in diff]==(['cs.c.o']if eligible else [] )
  for k,v in corpus.items():
   if v['arch']!=arch:continue
   for mode in (0,1):
    z=list(map(int,get(w/'records',b/'stock.so',b/'view.so',w/(k+'.text'),arch,v['address'],mode).split()));assert len(z)==11 and z[0]>0 and not any(z[2:])
    raw[k+'/'+str(mode)]=z[:2]
 save('images',images);save('guards',guards);save('record-counts',raw);assert len(raw)==24
 os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
 for arch in ('aarch64','riscv64','ppc64el'):
  b=w/arch;bytesets={t:(b/t).read_bytes()for t in ('stock','view')};length=max(map(len,bytesets.values()));bytesets={k:v.ljust(length,b'\0')for k,v in bytesets.items()};offsets=[i for i in range(0,length,4096) if bytesets['stock'][i:i+4096]!=bytesets['view'][i:i+4096]]
  path=b/'timed';path.write_bytes(bytesets['stock']);path.chmod(0o755);inode=path.stat().st_ino;seen=set()
  def visit(tag,k,mode,n):
   actual=tag.partition('+')[0];image=bytesets[actual]
   with path.open('r+b',buffering=0) as f:
    for i in offsets:f.seek(i);assert f.write(image[i:i+4096])==len(image[i:i+4096])
   assert path.stat().st_ino==inode
   if tag not in seen:assert digest(path.read_bytes())==digest(image);seen.add(tag)
   return list(map(int,get('setarch',isa,'-R',path,arch,w/(k+'.text'),mode,n,corpus[k]['address']).split()))
  for k,v in corpus.items():
   if v['arch']!=arch:continue
   for mode in (0,1,2):
    key=k+'/'+str(mode);n=max(1,math.ceil(18e6/visit('stock',k,mode,1)[0]));expect=visit('stock',k,mode,n)[2:];assert expect[0]>0
    rng=random.Random('dedicated-alias/'+key);labels=['view','view+copy','stock','stock+copy'];rows=[]
    for _ in range(17):
     rng.shuffle(labels);pairs={}
     for tag in labels+labels[::-1]:
      z=visit(tag,k,mode,n);assert z[2:]==expect;a=pairs.setdefault(tag,[0,0]);a[0]+=z[0];a[1]+=z[1]
     rows.append(pairs)
    timing[key]=dict(reps=n,checks=expect,cycles=rows);save('timings',timing)
  assert len(seen)==4
 assert len(timing)==36;save('complete',dict(complete=True,source=q,host=isa))
finally:
 n=sum(f.stat().st_size for f in w.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

