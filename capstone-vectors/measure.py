from pathlib import Path
import re,hashlib,io,json,math,os,platform,random,shlex,shutil,subprocess as sp,tempfile
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
r=Path(__file__).resolve().parent;root=r.parent;s=root/'source';e=root/'evidence';e.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes())
q=rd(r/'single.json')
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
 words=[(16<<26)|((n>>3)<<21)|(((n*13)&31)<<16)|(((n*7)&0x3fff)<<2)|(n&3)for n in range(256)]
 (w/'condition-domain.text').write_bytes(b''.join(x.to_bytes(4,'little')for x in words))
 profile=os.environ['PPC_BATCH_PROFILE'];assert isa in ('aarch64','x86_64')and profile in ('mixed','dedicated')
 for name in ('split-timing','batch-timing'):
  go('clang++','-O3','-std=c++17','-I',s/'include','-c',r/(name+'.cpp'),'-o',w/(name+'.o'))
 b=w/'dedicated';cli={};fingerprints={};expected={}
 for stage in ('stock','single'):
  select(stage)
  if stage=='stock':
   go('cmake','-G','Ninja','-S',s,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_PPC_SUPPORT=ON',*(['-DCAPSTONE_'+a+'_SUPPORT=ON'for a in ('X86','AARCH64','ARM','MIPS','RISCV')] if profile=='mixed' else []),'-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=ON','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF')
  go('cmake','--build',b,'--parallel','4','--target','cstool','capstone_static')
  lib,=b.rglob('libcapstone.a');tool,=[x for x in b.rglob('cstool')if x.is_file()]
  fingerprints[stage]=dict(tool=digest(tool.read_bytes()),archive=digest(lib.read_bytes()))
  for name in ('split-timing','batch-timing'):
   go('clang++',w/(name+'.o'),lib,'-lm','-o',w/(name+'-'+stage))
  cli[stage]={}
  for key in [*corpus,'condition-domain']:
   data=(w/(key+'.text')).read_bytes();addr=corpus[key]['address'] if key in corpus else 4096
   sample=data[:1024]
   for flag in ([],['-d'],['-s'],['-d','-s']):
    z=sp.run([tool,*flag,'ppc64',sample.hex(),format(addr,'x')],capture_output=True)
    pos=0;lines=0
    for line in z.stdout.decode().splitlines():
     match=re.match(r'^\s*([a-f0-9]+)  ((?:[a-f0-9]{2} )+)',line)
     if not match:continue
     word=bytes.fromhex(match[2]);assert int(match[1],16)==addr+pos and sample[pos:pos+len(word)]==word
     pos+=len(word);lines+=1
    if '-s' in flag:assert z.returncode==0 and pos==len(sample),(key,flag,pos,z.stderr)
    elif pos:assert z.returncode==0 and pos<=len(sample)
    else:assert z.returncode!=0 and b'invalid assembly code'in z.stderr,(key,flag,z)
    cli[stage][key+'/'+'+'.join(flag)]=dict(bytes=len(z.stdout),sha=digest(z.stdout),rc=z.returncode,stderr=z.stderr.decode(),consumed=pos,records=lines)
  row={}
  for key,v in corpus.items():
   for mode in range(3):
    args=['ppc64el',w/(key+'.text'),str(mode),'1',str(v['address'])]
    checks=[list(map(int,get(w/(name+'-'+stage),*args).split()))[2:]for name in ('split-timing','batch-timing')]
    assert checks[0]==checks[1],(stage,key,mode,checks);row[key+'/'+str(mode)]=checks[0]
  assert not expected or expected==row;expected=row
 assert cli['stock']==cli['single'] and len(cli['stock'])==36
 save('cli',cli);save('once',expected);save('links',fingerprints)
 os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
 images={tag:(w/('batch-timing-'+tag)).read_bytes()for tag in ('stock','single')};length=max(map(len,images.values()));images={k:v.ljust(length,b'\x00')for k,v in images.items()};offsets=[i for i in range(0,length,4096)if images['stock'][i:i+4096]!=images['single'][i:i+4096]]
 path=w/'batch-natural';path.write_bytes(images['stock']);path.chmod(0o755);inode=path.stat().st_ino;seen=set()
 def execute(tag,key,mode,n):
  actual=tag.partition('+')[0];img=images[actual]
  with path.open('r+b',buffering=0)as f:
   for i in offsets:f.seek(i);assert f.write(img[i:i+4096])==len(img[i:i+4096])
  assert path.stat().st_ino==inode
  if tag not in seen:assert digest(path.read_bytes())==digest(img);seen.add(tag)
  return list(map(int,get('setarch',isa,'-R',path,'ppc64el',w/(key+'.text'),mode,n,corpus[key]['address']).split()))
 for key in corpus:
  for mode in range(3):
   n=max(1,math.ceil(20e6/execute('stock',key,mode,1)[0]));check=execute('stock',key,mode,n)[2:];labels=['stock','stock+copy','single','single+copy'];rng=random.Random('public-batch-rows/'+key+'/'+str(mode));rows=[]
   for _ in range(23):
    rng.shuffle(labels);vals={}
    for l in labels+labels[::-1]:
     x=execute(l,key,mode,n);assert x[2:]==check;v=vals.setdefault(l,[0,0]);v[0]+=x[0];v[1]+=x[1]
    rows.append(vals)
   timing[key+'/'+str(mode)]=dict(check=check,reps=n,cycles=rows);save('timings',timing)
 assert len(timing)==24 and len(seen)==4
 save('complete',dict(complete=True,source=q,host=isa,profile=profile,tests=expected))
finally:
 n=sum(f.stat().st_size for f in w.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=n))
