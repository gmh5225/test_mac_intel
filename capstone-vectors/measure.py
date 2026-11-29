from pathlib import Path
import hashlib,io,json,math,os,platform,random,shlex,shutil,subprocess as sp,tempfile
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
r=Path(__file__).resolve().parent;root=r.parent;s=root/'source';e=root/'evidence';e.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes())
q=rd(r/'scoped.json')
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
  if name!='arm64':continue
  arch,machine=config;p=w/(name+'.deb');go('curl','--retry','3','--max-time','120','-fsSL',row['url'],'-o',p);assert digest(p.read_bytes())==row['package_sha256']
  for cmd in ('ls','cp','sort','wc','cat','du','head','mkdir'):
   orig=deb_binary(p,cmd);elf=ELFFile(io.BytesIO(orig));assert elf.little_endian and elf.elfclass==64 and elf['e_machine']==machine
   sec=elf.get_section_by_name('.text');data=sec.data();k=arch+'-'+cmd;(w/(k+'.text')).write_bytes(data)
   corpus[k]=dict(arch=arch,source=row['url'],package=row['package_sha256'],binary=digest(orig),text=digest(data),bytes=len(data),address=sec['sh_addr'])
  p.unlink()
 assert len(corpus)==8;save('programs',corpus)
 go('clang','-target','aarch64-linux-gnu','-c',r/'conditions.s','-o',w/'conditions.o')
 with (w/'conditions.o').open('rb') as ff:data=ELFFile(ff).get_section_by_name('.text').data()
 assert len(data)==3968*4;(w/'condition-domain.text').write_bytes(data)
 go('clang++','-O3','-std=c++17','-I',s/'include','-c',r/'split-timing.cpp','-o',w/'driver.o')
 go('clang++','-O2','-std=c++17','-I',s/'include',r/'split-records.cpp','-ldl','-o',w/'records');(w/'counters.c').write_text('unsigned long long stream_census[9];\n')
 for arch,flags in [('aarch64',['AARCH64']),('mixed',['AARCH64','ARM','PPC','MIPS','RISCV','X86'])]:
  b=w/arch;images[arch]={};guards[arch]={}
  for tag in ('stock', 'packed', 'scoped'):
   select(tag)
   if tag=='stock':
    go('cmake','-G','Ninja','-S',s,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',*['-DCAPSTONE_'+x+'_SUPPORT=ON' for x in flags])
   go('cmake','--build',b,'--parallel','4','--target','capstone_static');lib,=b.rglob('libcapstone.a')
   exe=b/'program';go('clang++',w/'driver.o',lib,'-lm','-o',exe);shutil.copy2(exe,b/tag)
   objs={f.relative_to(b).as_posix():digest(f.read_bytes())for f in b.rglob('*.c.o')}
   images[arch][tag]=dict(archive=digest(lib.read_bytes()),exe=digest(exe.read_bytes()),objects=objs)
   from elftools.elf.relocation import RelocationSection
   with next(b.rglob('AArch64InstPrinter.c.o')).open('rb')as f:
    elf=ELFFile(f);sy=elf.get_section_by_name('.symtab')
    funcs={}
    for sym in sy.iter_symbols():
     if sym.name not in ('printCondCode','printInverseCondCode','printInstruction','AArch64_printInst') or not sym.entry.st_size:continue
     sec=elf.get_section(sym.entry.st_shndx);start=sym.entry.st_value;size=sym.entry.st_size;rel=[]
     for rs in elf.iter_sections():
      if not isinstance(rs,RelocationSection)or rs['sh_info']!=sym.entry.st_shndx:continue
      target=elf.get_section(rs['sh_link'])
      for rr in rs.iter_relocations():
       off=rr['r_offset']
       if start<=off<start+size:
        name=target.get_symbol(rr['r_info_sym']).name
        if name:rel.append([off-start,name])
     funcs[sym.name]=dict(offset=start,bytes=size,code=digest(sec.data()[start:start+size]),relocations=rel)
    assert {'printCondCode','printInverseCondCode'}<=funcs.keys()
    regions={sec.name:sec['sh_size']for sec in elf.iter_sections()if sec['sh_flags']&2 and sec['sh_size']}
   save('object-'+arch+'-'+tag,dict(sections=regions,functions=funcs))
   go('clang','-shared','-fPIC',w/'counters.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',b/(tag+'.so'))
   row=next(v for v in rd(b/'compile_commands.json')if Path(v['file']).name=='cs.c');args=shlex.split(row['command']);args=args[:args.index('-o')]
   go(*args,'-I',s,r/'conditions.c',lib,'-lm','-o',b/'guard',cwd=row['directory']);guards[arch][tag]=int(get(b/'guard'));assert guards[arch][tag]==131328
  imgs=images[arch]
  active=isa=='aarch64' and arch=='aarch64'
  assert imgs['scoped']==imgs['packed' if active else 'stock'],(arch,isa,{t:imgs[t]['exe'] for t in imgs})
  assert imgs['packed']['objects'].keys()==imgs['stock']['objects'].keys()
  assert [Path(k).name for k,v in imgs['stock']['objects'].items() if v!=imgs['packed']['objects'][k]]==['AArch64InstPrinter.c.o']
  commands=rd(b/'compile_commands.json')
  enabled=[Path(x['file']).name for x in commands if 'CAPSTONE_AARCH64_PACKED_CONDITION_NAMES' in x['command']]
  assert enabled==(['AArch64InstPrinter.c'] if active else []),(arch,isa,enabled)
  for unit in ('aarch64_scan','aarch64_postprocess'):
   go(*args,'-I',s,s/'tests/unit'/(unit+'.c'),lib,'-lm','-o',b/unit,cwd=row['directory']);go(b/unit)
  save('qualify-'+arch,dict(active=active,enabled=enabled,units=['aarch64_scan','aarch64_postprocess'],comparison='packed' if active else 'stock',archive=imgs['scoped']['archive'],exe=imgs['scoped']['exe']))
  for k,v in dict(corpus,**{'condition-domain':dict(address=4096)}).items():
   for mode in (0,1):
    for tag in ('packed','scoped'):
     z=list(map(int,get(w/'records',b/'stock.so',b/(tag+'.so'),w/(k+'.text'),arch if arch!='mixed'else'aarch64',v['address'],mode).split()))
     assert len(z)==11 and z[0]>0 and not any(z[2:]);raw[arch+'/'+tag+'/'+k+'/'+str(mode)]=z[:2]
     if k=='condition-domain':assert z[:2]==[3968,0]
  # Count the two condition printers on a separate copy of the library. The timed images above are already linked.
  printer=s/'arch/AArch64/AArch64InstPrinter.c';before=printer.read_text();v=before
  for idx,name in enumerate(('printCondCode','printInverseCondCode')):
   at='void '+name+'(MCInst *MI, unsigned OpNum, SStream *O)\n{';assert v.count(at)==1
   v=v.replace(at,at+'\n\textern unsigned long long stream_census[9];\n\t++stream_census['+str(idx)+'];')
  printer.write_text(v);go('cmake','--build',b,'--parallel','4','--target','capstone_static')
  go('clang','-shared','-fPIC',w/'counters.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',b/'traced.so');printer.write_text(before)
  calls={}
  for k,v in dict(corpus,**{'condition-domain':dict(address=4096)}).items():
   z=list(map(int,get(w/'records',b/'stock.so',b/'traced.so',w/(k+'.text'),'aarch64',v['address'],0).split()))
   assert z[:2]==raw[arch+'/scoped/'+k+'/0']and z[2]>0 and not any(z[4:]);calls[k]=z[2:4]
  assert calls['condition-domain'][1]>0;save('condition-calls-'+arch,calls)
 save('images',images);save('guards',guards);save('record-counts',raw);assert len(raw)==72
 os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
 for arch in ('aarch64','mixed'):
  b=w/arch;bytesets={t:(b/t).read_bytes()for t in ('stock', 'packed', 'scoped')};length=max(map(len,bytesets.values()));bytesets={k:v.ljust(length,b'\0')for k,v in bytesets.items()};offsets=[i for i in range(0,length,4096) if len({v[i:i+4096] for v in bytesets.values()})>1]
  path=b/'timed';path.write_bytes(bytesets['stock']);path.chmod(0o755);inode=path.stat().st_ino;seen=set()
  def visit(tag,k,mode,n):
   actual=tag.partition('+')[0];image=bytesets[actual]
   with path.open('r+b',buffering=0) as f:
    for i in offsets:f.seek(i);assert f.write(image[i:i+4096])==len(image[i:i+4096])
   assert path.stat().st_ino==inode
   if tag not in seen:assert digest(path.read_bytes())==digest(image);seen.add(tag)
   return list(map(int,get('setarch',isa,'-R',path,'aarch64',w/(k+'.text'),mode,n,corpus[k]['address']).split()))
  for k,v in corpus.items():
   assert v['arch']=='aarch64'
   for mode in (0,1,2):
    key=arch+'/'+k+'/'+str(mode);n=max(1,math.ceil(18e6/visit('stock',k,mode,1)[0]));expect=visit('stock',k,mode,n)[2:];assert expect[0]>0
    rng=random.Random('dedicated-alias/'+key);labels=[a+b for a in ['packed','scoped','stock']for b in ('','+copy')];rows=[]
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

