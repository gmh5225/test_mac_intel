from pathlib import Path
import hashlib
import json
import shutil
import subprocess as sp
import tempfile
import urllib.request
p=Path(__file__).resolve().parent
out=p.parent/'evidence';out.mkdir(exist_ok=True)
rev='a43277c0dc64c02be3f5d713438f315ecffde2b9'
files={
    'include/cv32e40p_pkg.sv':'3fee39d262ef44bff6ee00b591fe08830e5e35cdd1b9e5eb9eb06da6f6525805',
    'include/cv32e40p_apu_core_pkg.sv':'33d7c06b0fef3ae2c8814b040abe3cdaa23065cf12643de20e8275f44f97abe1',
    'include/cv32e40p_fpu_pkg.sv':'ae738f408ba2ade41bfcf0488c8f611a2c39b26915191890dac907b8a7a518e5',
    'cv32e40p_decoder.sv':'6e12f673e05380e34a35c38d8ee8b6878935d96b6f2dfda72c67f8a6e92a6e4e'}
src=json.loads((p/'source.json').read_bytes())
words={}
def insert(word,ok):
    n=f'{word:08x}'
    assert n not in words or words[n]==ok
    words[n]=ok
for word,bits in [(0x400372fb,3),(0x400362fb,4),(0x480372fb,3),(0x480362fb,4),(0x500372fb,3),(0x500362fb,4),(0xc01312db,2)]:
    for i in range(32 if bits==2 else 64):
        fields=i<<25 if bits==2 else (i&1)<<25 | (i>>1)<<20
        insert(word|fields,[0,int(i<1<<bits)])
for word in [0x867332ab,0x0002e00b,0x001302db,0x4005350b,0x907332ab,0x0003028b,0x007302fb]:
    insert(word,[0,1])
examples=json.loads((p/'embench.json').read_bytes())
for word in examples:insert(int(word,16),[0,1])
insert(0x00000013,[1,1]);insert(0xffffffff,[0,0])
stdin=''.join(w+'\n' for w in words)
def run(*cmd):sp.run(cmd,check=True)
def get(*cmd):return sp.check_output(cmd,text=True).strip()
def scan(*cmd):
    rows=sp.check_output(cmd,input=stdin,text=True).splitlines()
    records={k:int(v) for k,v in (line.split() for line in rows)}
    assert list(records)==list(words) and len(records)==len(rows)
    return records
def save(n,v):(out/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
tmp=Path(tempfile.mkdtemp());cs=p.parent/'capstone';report=dict(complete=False,rtl_commit=rev,rtl_files=files,samples=len(words),embench_instructions=len(examples),source=src,hardware={},comparisons={})
try:
    rtl=[]
    for name,h in files.items():
        f=tmp/Path(name).name;raw=urllib.request.urlopen('https://raw.githubusercontent.com/openhwgroup/cv32e40p/'+rev+'/rtl/'+name,timeout=60).read();assert hashlib.sha256(raw).hexdigest()==h;f.write_bytes(raw);rtl.append(f)
    truth={}
    for i in (0,1):
        b=tmp/('model'+str(i))
        run('verilator','--cc','--exe','--build','-j','2','-Wno-fatal','--top-module','cv32e40p_decoder','--Mdir',b,'-GCOREV_PULP='+str(i),'-GCOREV_CLUSTER='+str(i),*rtl,p/'rtl.cpp')
        truth[i]=scan(b/'Vcv32e40p_decoder');report['hardware'][i]=dict(legal=sum(truth[i].values()),manual_differences=[k for k in words if truth[i][k]!=words[k][i]])
    report['verilator']=get('verilator','--version');save('hardware',report)
    assert not any(z['manual_differences'] for z in report['hardware'].values()),report['hardware']
    base=src['base']['commit'];assert get('git','-C',cs,'rev-parse','HEAD')==base
    for tag in ('base','inplace','outlined'):
        # In this disposable CI checkout, restore the base before applying each independent test tree.
        run('git','-C',cs,'read-tree','--reset','-u',base)
        if tag!='base':
            f=p/(tag+'.patch');assert hashlib.sha256(f.read_bytes()).hexdigest()==src[tag]['sha256'];run('git','-C',cs,'apply','--index',f)
        assert get('git','-C',cs,'write-tree')==src[tag]['tree']
        b=tmp/'build';run('cmake','-G','Ninja','-S',cs,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_RISCV_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF');run('cmake','--build',b,'--parallel','3','--target','capstone_static')
        lib,=b.rglob('libcapstone.a');exe=tmp/'probe';run('clang','-std=c11','-O2','-I',cs/'include',p/'capstone.c',lib,'-lm','-o',exe)
        for i in (0,1):
            seen=scan(exe,str(i));diff=[k for k in words if truth[i][k]!=seen[k]];report['comparisons'][tag+'/'+str(i)]=dict(legal=sum(seen.values()),different=len(diff),first=diff[:10])
            assert (not diff) if tag!='base' else bool(diff),(tag,i,diff[:12])
    report['complete']=True
finally:
    total=sum(f.stat().st_size for f in tmp.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(tmp);save('complete',report);save('cleanup',dict(removed=not tmp.exists(),bytes=total))

