from pathlib import Path
from collections import defaultdict
import hashlib,io,json,math,os,platform,random,statistics,struct,subprocess as sp,zipfile

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    digest=lambda raw:hashlib.sha256(raw).hexdigest()
    rd=lambda path:json.loads(path.read_bytes())
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    spec=rd(r/'source.json');known=rd(r/'known-images.json');inputs={key:cases[key+'/0'] for key in ('libmvec-amd64','openssl-ifma','openssl-expanded','putty-64-0.85','putty-complete','libssl3t64-amd64')};imgs={};rows={}
    for tag in spec:
        if tag!='base':
            f=r/(tag+'.patch');assert digest(f.read_bytes())==spec[tag]['sha256'];run('git','-C',base,'apply','--index',f);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==spec[tag]['tree']
        exe=w/('score-'+tag);run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe)
        imgs[tag]=dict(archive=digest(lib.read_bytes()),score=digest(exe.read_bytes()))
        if tag in ('base','entry'):assert all(v==known[tag][k] for k,v in imgs[tag].items())
        save('images',imgs)
        unmodified=imgs[tag]['archive'];source=base/'cs.c';old=source.read_bytes();anchor=b'MCInst_InitX86(&mci);';assert old.count(anchor)==1
        try:
            source.write_bytes(old.replace(anchor,b'extern unsigned long long full_records; ++full_records; '+anchor))
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            prog=w/'census';run('clang++','-std=c++17','-O2','-I',base/'include',r/'census.cpp',lib,'-lm','-o',prog)
            for name,(_,data,idx,bits) in inputs.items():
                assert str(bits)=='64';expected=sum(int(line.split()[1]) for line in Path(idx).read_text().splitlines() if line.strip())
                for mode in (1,2):
                    key=name+'/'+str(mode);h={};ws=[];tot=None
                    for line in get(prog,data,idx,str(mode)).splitlines():
                        if line.startswith('T '):tot=list(map(int,line[2:].split()))
                        elif line.startswith('W '):ws.append(tuple(map(int,line[2:].split())))
                        else:
                            kind,direct,full,word,bucket=line.split(' ',4);assert kind=='R';h[bucket]=[int(direct),int(full),word]
                    assert tot[0]==expected and sum(z[0]+z[1] for z in h.values())==tot[1]
                    rows.setdefault(tag,{})[key]=dict(total=tot,histogram=h)
            save('counts-'+tag,rows[tag])
        finally:
            run('git','-C',base,'checkout-index','--force','--index','--','cs.c')
            assert source.read_bytes()==old
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            assert digest(lib.read_bytes())==unmodified
    for k,v in rows['base'].items():
        a=v['histogram'];b=rows['entry'][k]['histogram'];c=rows['records'][k]['histogram']
        assert rows['base'][k]['total']==rows['entry'][k]['total']==rows['records'][k]['total'] and a==b and b.keys()==c.keys()
        for key,(direct,full,_) in b.items():
            assert sum(c[key][:2])==direct+full and c[key][1]<=full
            if c[key][1]!=full:assert '|evex/' in key and '/m' in key
    save('complete',dict(complete=True,source=spec,images=imgs,modules=len(inputs),iced=m['iced_revision']))
