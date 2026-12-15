from vlc import cases as vlc_cases
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from fixed_program import FixedProgram
import hashlib,io,json,math,os,random,subprocess as sp
def check_public(r,w,base,cases,save,host):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
    ref=rd(r/'arm-inputs.json');foreign=rd(r/'previous-inputs.json')
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    test=w/'foreign-check';run('clang++','-std=c++17','-O2','-I',base/'include',r/'foreign-records.cpp','-ldl','-o',test)
    rows={};files={};checks={}
    for q in rd(r/'training.json'):
        arch=q['arch'];deb=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb);assert sha(deb.read_bytes())==q['package_sha256']==foreign[arch]['package']
        for cmd in (('ls','cat','cp') if arch in ('arm','arm64','riscv64','ppc64el','mips64el') else ('ls',)):
            data=deb_binary(deb,cmd);sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text');raw=sec.data();address=sec['sh_addr'];key=arch+'-'+cmd
            if arch=='arm':assert sha(raw)==ref[cmd]['text'] and sha(data)==ref[cmd]['binary'] and address==ref[cmd]['address']
            if cmd=='ls':assert sha(raw)==foreign[arch]['text'] and sha(data)==foreign[arch]['binary']
            path=w/(key+'.text');path.write_bytes(raw);files[key]=('aarch64' if arch=='arm64' else arch,path,address);rows[key]=dict(text=sha(raw),binary=sha(data),bytes=len(raw),address=address)
            checks[key]={}
            for t in ('linked','raw'):
                values=list(map(int,get(test,w/(t+'base.so'),w/(t+'entry.so'),path,arch).split()));assert len(values)==3 and min(values)>0
                checks[key][t]=values
            assert checks[key]['linked'] == checks[key]['raw']
        deb.unlink()
    assert len(checks)==15
    save('public-records',checks);save('public-inputs',rows)
