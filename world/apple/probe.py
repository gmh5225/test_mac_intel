"""Run independently linked legacy readers against a single input/repeat grid.
Only the X86WordDecoder translation unit may differ. Generated records are
checked first and never retained in the runner or uploaded."""
import hashlib, json, math, os, platform, re, shutil, subprocess as sp
from pathlib import Path
import time
out=Path('evidence')
root=Path('capstone-word')
arch=platform.machine()
spec=json.load(open('apple/variants.json'))[arch]
cases={c['name']:c for c in json.load(open(out/'corpus.json')) if c['bits'] in (16,32,64)}
for c in cases.values():
    c['path']=str(out/c['path'])
def sha(file):
    h=hashlib.sha256()
    with open(file,'rb') as f:
        for block in iter(lambda:f.read(524288),b''):
            h.update(block)
    return h.hexdigest()
def run(args,**kwargs):
    return sp.run(args,check=True,stdout=sp.PIPE,**kwargs).stdout
def git(*args,**kw):
    return run(['git','-C',root,*args],**kw).decode().strip()
def commit():
    git('diff','--exit-code')
    return git('write-tree')

"""Parse only two SHA256 pinned .bin members as bounded instruction stream data."""
from pathlib import Path
import os,json,hashlib,io,subprocess as sp,tarfile,tempfile
def bootsha(b):return hashlib.sha256(b).hexdigest()
def generate(spec,dst):
 o=spec
 assert o['package'].startswith('https://deb.debian.org/debian/pool/main/s/syslinux/')
 assert o['package_sha256']=='2abf8dcb2bd456a4fc667f86e7d9d772de720389e3655a0e18c260e1d15f66a9'
 with tempfile.TemporaryDirectory(dir=dst)as temp:
  p=Path(temp)/'data.deb'
  sp.run(['curl','-fsSL','--max-filesize','8000000','--proto','=https','--retry','3','--max-time','100','-o',p,o['package']],check=True)
  assert bootsha(p.read_bytes())==o['package_sha256']
  blob=p.read_bytes()
  assert blob[:8]==b'!<arch>\n'
  pos=8;data=None
  while pos+60<=len(blob):
   field=blob[pos:pos+16].decode().strip().rstrip('/')
   size=int(blob[pos+48:pos+58])
   assert size>=0 and pos+60+size<=len(blob)
   if field.startswith("data.tar."):
    assert data is None
    data=blob[pos+60:pos+60+size]
   pos+=60+size+(size&1)
  assert data
  with tarfile.open(fileobj=io.BytesIO(data))as td:
   for name in ('mbr','gptmbr'):
    item=o['images'][name]; m=td.getmember(item['member'])
    assert m.size==item['bytes']==440 and m.isfile()
    b=td.extractfile(m).read();assert bootsha(b)==item['binary_sha256']
    assert item['ranges']==[[0,31,31744],[31,(63 if name=='mbr' else 151),1567]]
    stream=b[:item['end']]
    assert len(stream)==(94 if name=='mbr' else 182)
    out=dst/('syslinux-'+name+'.text')
    if out.exists():assert out.read_bytes()==stream
    else:out.write_bytes(stream)
    print(name,len(stream),bootsha(stream))
  print('retire package',p.stat().st_size)

import itertools
expected={'scalar16': 'de306dfcd6a989ae3e24d022828ae8f0dd8e5ddcc6e50383cc5a1c5421582e94', 'syslinux-mbr': '076ce84733599e4a8b9d3765a0571ebd363db0720080a16b6770f1b6760f25a6', 'syslinux-gptmbr': '69085dd31635968e526a7db6791fde00f2478a0d6f884e293aebfdcfcd2f87ee'}
bootdir=Path('build/probe-inputs')
bootdir.mkdir()
generate({'package': 'https://deb.debian.org/debian/pool/main/s/syslinux/syslinux-common_6.04~git20190206.bf6db5b4+dfsg1-3.2_all.deb', 'source': 'https://deb.debian.org/debian/pool/main/s/syslinux/syslinux_6.04~git20190206.bf6db5b4+dfsg1.orig.tar.xz', 'package_sha256': '2abf8dcb2bd456a4fc667f86e7d9d772de720389e3655a0e18c260e1d15f66a9', 'source_sha256': '46169f43dabb5f6cb33a3f6fb79a61008179326756481845c0a42d429d0c5bee', 'images': {'mbr': {'member': './usr/lib/syslinux/mbr/mbr.bin', 'binary_sha256': '4746f74bc9b9d3d579c41988a4a29bb7ac932ad1c70470ea779ea161eb799b64', 'bytes': 440, 'ranges': [[0, 31, 31744], [31, 63, 1567]], 'end': 94}, 'gptmbr': {'member': './usr/lib/syslinux/mbr/gptmbr.bin', 'binary_sha256': 'd2a9081727f91f4c38494e52cdeb86ebd9009fead17a739effbad4011c581d1f', 'bytes': 440, 'ranges': [[0, 31, 31744], [31, 151, 1567]], 'end': 182}}},bootdir)
for name,digest in expected.items():
    if name.startswith("syslinux-"):
        cases[name]={'bits':16,'name':name,'path':str(bootdir/(name+'.text'))}
    assert cases[name]['bits']==16 and sha(cases[name]['path'])==digest

control=Path('apple/tree').read_text().strip()
assert control==commit() and arch in ('arm64','x86_64')
host=dict(arch=arch,sha=run(['git','rev-parse','HEAD']).decode().strip(),
          control=control,files={c['name']:sha(c['path']) for c in cases.values()},
          trials=sha('apple/variants.json'),reader=sha('apple/probe.py'),compiled={})
probes=Path('build/probes')
probes.mkdir()
exes={}
def preserve(name,kind,tree):
    directory=Path('build')/('tools-'+kind)
    archive=Path('build')/kind/'libcapstone.a'
    exe=probes/name
    snapshot=probes/(name+'-records')
    for output,suffix in [(exe,'compare'),(snapshot,'snapshot')]:
        shutil.copyfile(directory/('decoder-'+suffix),output)
        output.chmod(0o755)
    exes[name]=exe
    fat=run(['lipo','-archs',exe]).decode().strip()
    assert fat==arch,(fat,arch)
    obj=list((Path('build')/kind).rglob('X86WordDecoder.c.o'))
    decoder=list((Path('build')/kind).rglob('X86DisassemblerDecoder.c.o'))
    assert len(obj)==len(decoder)==1,(obj,decoder)
    lines=run(['nm','-nm',obj[0]]).decode().splitlines()
    syms=[l for l in lines if re.search(r'X86_disasmIter.*16|legacy16',l,re.I)]
    dis=run(['otool','-tvV',obj[0]]).decode().splitlines()
    take=False
    with open(out/(name+'-scan.txt'),'x') as f:
        for line in dis:
            if line.endswith(':') and line.startswith('_'):
                take=bool(re.search('X86_disasmIter.*16|legacy16',line,re.I))
            if take:print(line,file=f)
    host['compiled'][name]=dict(tree=tree,exe=sha(exe),snapshot=sha(snapshot),
                                  archive=sha(archive),object=sha(obj[0])+':'+sha(decoder[0]),symbols=syms,arch=fat)
    (out/'meta.json').write_text(json.dumps(host,indent=2,sort_keys=True))
    print(name,tree,sha(obj[0]),flush=True)

preserve('next','next',run(['git','-C','capstone-next','rev-parse','HEAD^{tree}']).decode().strip())
preserve('base','word',control)
for name,val in spec.items():
    patch=val['patch'].encode()
    git('apply','--index','--whitespace=error',input=patch)
    try:
        tree=commit()
        assert tree==val['tree']
        assert set(git('diff','--name-only','--cached',control).splitlines())=={'arch/X86/X86Legacy16Output.h'}
        sp.run(['cmake','--build','build/word','--parallel','3','--target','capstone_static'],check=True)
        sp.run(['cmake','--build','build/tools-word','--parallel','2'],check=True)
        preserve(name,'word',tree)
    finally:
        git('apply','--index','-R','--whitespace=error',input=patch)
        assert commit()==control
dups={}
for k,v in host['compiled'].items():
    dups.setdefault(v['object'],[]).append(k)
# Identical code generation is a useful negative result, not a speedup.
print('identical objects:',[v for v in dups.values() if len(v)>1])
def record(name,args):
    with sp.Popen([probes/(name+'-records'),*args],stdout=sp.PIPE,stderr=sp.PIPE) as p:
        h=hashlib.sha256()
        total=0
        for chunk in iter(lambda:p.stdout.read(262144),b''):
            h.update(chunk)
            total+=len(chunk)
        counts=json.loads(p.stderr.read())
        assert p.wait()==0 and total
        return [counts,total,h.hexdigest()]
with (out/'serialized.jsonl').open('x') as log:
    for sample in expected:
        c=cases[sample]
        for att,text,detail in itertools.product((0,1),repeat=3):
            args=[str(c['bits']),str(att),str(text),str(detail),'0',c['path']]
            ref=record('next',args)
            for name in exes:
                val=ref if name=='next' else record(name,args)
                print(json.dumps([sample,args,name,val]),file=log,flush=True)
                assert ref==val,(name,sample,att)
print('records verified')
def measure(label,c,n,mode):
    exe=exes['base' if label=='iced' else label]
    library='iced' if label=='iced' else 'capstone'
    item=json.loads(run([exe,library,mode,str(c['bits']),str(n),c['path']]))
    assert item['library']==library and item['mode']==mode and item['bits']==c['bits'] and item['repeats']==n
    assert item['wall_ns']>0 and item['cpu_ns']>0
    return item
def result(row):
    return {k:v for k,v in row.items() if k not in ('wall_ns','cpu_ns')}
def matrix(log,mode,sample,names):
    c=cases[sample]
    count=1
    while True:
        warm=measure('base',c,count,mode)
        if warm['cpu_ns']>=4e6 or count>=100000:break
        count*=8
    rep=max(1,min(1000000,math.ceil(count*65e6/warm['cpu_ns'])))
    baseline={}
    for label in names:
        res=result(measure(label,c,rep,mode))
        if label!='iced' and 'base' in baseline:
            assert baseline['base']==res,(baseline['base'],res,label)
        baseline[label]=res
    size=len(names)
    # Williams order, followed by reversal; each implementation gets
    # every slot twice. Calibration is outside the timed rows.
    start=[0]+[(i+1)//2 if i%2 else -i//2 for i in range(1,size)]
    for visit in range(2*size):
        order=[names[(i+visit)%size] for i in start]
        if visit>=size:order.reverse()
        for slot,label in enumerate(order):
            row=measure(label,c,rep,mode)
            assert result(row)==baseline[label]
            info=dict(row,case=sample,visit=visit,slot=slot,variant=label,
                      load=os.getloadavg(),finished=time.monotonic_ns())
            print(json.dumps(info,separators=(',',':')),file=log,flush=True)
    print(sample,mode,rep,'x',size*2)
with (out/'probe.jsonl').open('x') as log:
    for sample in expected:
        for mode in ('detail','format','scan'):
            matrix(log,mode,sample,['base','next','iced',*spec])
for k,v in host['compiled'].items():
    assert v['exe']==sha(exes[k]) and v['snapshot']==sha(probes/(k+'-records'))
assert host['files']=={c['name']:sha(c['path']) for c in cases.values()}
with (out/'results.sha256').open('x') as f:
    for p in sorted(out.glob('*')):
        if p.is_file() and p.name!='results.sha256':
            print(sha(p),p.name,sep='  ',file=f)
shutil.rmtree(bootdir)
shutil.rmtree(probes)
