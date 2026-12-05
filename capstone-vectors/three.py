from pathlib import Path
from collections import defaultdict
import hashlib,io,json,math,os,platform,random,statistics,struct,subprocess as sp,zipfile

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    digest=lambda raw:hashlib.sha256(raw).hexdigest()
    rd=lambda path:json.loads(path.read_bytes())
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    spec=rd(r/'source.json');known=rd(r/'known-images.json');ref=rd(r/'extensions.json');domain=rd(r/'verified-domains.json')
    blob=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url']]);assert digest(blob)==ref['package']
    inputs={}
    with zipfile.ZipFile(io.BytesIO(blob)) as f:
        for name,s in ref['modules'].items():
            raw=f.read(name);pe=struct.unpack_from('<I',raw,60)[0];n=struct.unpack_from('<H',raw,pe+6)[0];a=pe+24+struct.unpack_from('<H',raw,pe+20)[0]
            sec,=[i for i in range(a,a+40*n,40) if raw[i:i+8].rstrip(b'\0')==b'.text']
            size,rva,_,pos=struct.unpack_from('<IIII',raw,sec+8);body=raw[pos:pos+size]
            assert digest(raw)==s['file_sha256'] and digest(body)==s['text_sha256'] and len(body)==s['bytes']
            data=w/(name+'.bin');data.write_bytes(body);inputs[name]=(data,s['base'])
    imgs={};rows={};windows={};isa=platform.machine()
    for tag in spec:
        if tag!='base':
            f=r/(tag+'.patch');assert digest(f.read_bytes())==spec[tag]['sha256'];run('git','-C',base,'apply','--index',f);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==spec[tag]['tree']
        exe=w/('score-'+tag);run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe)
        imgs[tag]=dict(archive=digest(lib.read_bytes()),score=digest(exe.read_bytes()))
        if tag in known:assert all(v==known[tag][k] for k,v in imgs[tag].items())
        save('images',imgs)
        unmodified=imgs[tag]['archive'];source=base/'cs.c';old=source.read_bytes();anchor=b'MCInst_InitX86(&mci);';assert old.count(anchor)==1
        try:
            source.write_bytes(old.replace(anchor,b'extern unsigned long long full_records; ++full_records; '+anchor))
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            prog=w/'census';run('clang++','-std=c++17','-O2','-I',base/'include',r/'census.cpp',lib,'-lm','-o',prog)
            for name,(data,addr) in inputs.items():
                expected=domain[name]['fixed/public'];expected=[expected['equal_bytes'],expected['accepted'],expected['rejected']]
                for mode in (1,2):
                    key=name+'/'+str(mode);h={};ws=[];tot=None
                    for line in get(prog,data,str(addr),str(mode)).splitlines():
                        if line.startswith('T '):tot=list(map(int,line[2:].split()))
                        elif line.startswith('W '):ws.append(tuple(map(int,line[2:].split())))
                        else:
                            kind,direct,full,word,bucket=line.split(' ',4);assert kind=='R';h[bucket]=[int(direct),int(full),word]
                    assert tot==expected and sum(z[0]+z[1] for z in h.values())==tot[1]
                    rows.setdefault(tag,{})[key]=dict(total=tot,histogram=h)
                    if tag=='scoped' and mode==1:windows[name]=ws
            save('counts-'+tag,rows[tag])
        finally:
            run('git','-C',base,'checkout-index','--force','--index','--','cs.c')
            assert source.read_bytes()==old
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            assert digest(lib.read_bytes())==unmodified
    for oldtag,newtag in [('base','entry'),('entry','bare'),('bare','segment')]:
        for k,v in rows[oldtag].items():
            old=v['histogram'];new=rows[newtag][k]['histogram'];assert old.keys()==new.keys()
            for key,(direct,full,_) in old.items():
                assert sum(new[key][:2])==direct+full and new[key][1]<=full,(newtag,k,key)
                if new[key][1]<full:
                    op=key.split('|')[1];assert op.startswith('0f') if newtag=='entry' else op[:2] in ('a0','a1','a2','a3'),(newtag,k,key)
                    if newtag!='entry':assert ('p' in op.split('/')[0])==(newtag=='segment'),(newtag,k,key)
    assert all(len(v)==22 for v in rows.values())
    save('complete',dict(complete=True,source=spec,images=imgs,iced=m['iced_revision'],modules=len(inputs)))
