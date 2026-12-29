"""Run independently linked scan readers against a single input/repeat grid.
Only the certified x86 source set may differ. Generated records are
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
    syms=[l for l in lines if re.search(r'next|_scan|_select|legacy16',l,re.I)]
    dis=run(['otool','-tvV',obj[0]]).decode().splitlines()
    take=False
    with open(out/(name+'-scan.txt'),'x') as f:
        for line in dis:
            if line.endswith(':') and line.startswith('_'):
                take=bool(re.search('cs_disasm_iter|next.*(ID|Scan|SplitMap|Vector|Masked)|legacy16|X86_disasmIter.*16',line,re.I))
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
        assert set(git('diff','--name-only','--cached',control).splitlines())<=set(['arch/X86/X86WordDecode.h', 'arch/X86/X86WordDecoder.c', 'arch/X86/X86DisassemblerDecoder.c', 'arch/X86/X86Legacy16Output.h', 'arch/X86/X86GenWordScan.inc', 'suite/synctools/x86_word_scan.cpp'])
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
    for sample in ['scalar16','scalar32','scalar64','simd64-synthetic','putty-pe32','putty-amd64']:
        c=cases[sample]
        for att in (0,1):
            args=[str(c['bits']),str(att),'0','0','0',c['path']]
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
    rep=max(1,min(1000000,math.ceil(count*100e6/warm['cpu_ns'])))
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
    for sample in ['scalar64','scalar32','simd64-synthetic','putty-pe32','putty-amd64','amd64-bash','i386-bash','amd64-openblas','amd64-crypto']:
        matrix(log,'scan',sample,['base','next','iced',*spec])
    for mode in ('scan','format','detail'):
        matrix(log,mode,'scalar16',['base','next','iced',*spec])
    if arch=='x86_64':
        for sample in ['putty-pe32','i386-bash','amd64-openblas','amd64-crypto']:
            for mode in ('format','detail'):
                matrix(log,mode,sample,['base','next','iced',*spec])
for k,v in host['compiled'].items():
    assert v['exe']==sha(exes[k]) and v['snapshot']==sha(probes/(k+'-records'))
assert host['files']=={c['name']:sha(c['path']) for c in cases.values()}
with (out/'results.sha256').open('x') as f:
    for p in sorted(out.glob('*')):
        if p.is_file() and p.name!='results.sha256':
            print(sha(p),p.name,sep='  ',file=f)
shutil.rmtree(probes)
