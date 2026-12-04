from pathlib import Path
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from public_clients import link
from fixed_program import FixedProgram
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
def group(r,w,base,build,lib,ice,flags,save,m,cases):
    host=platform.machine();rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest();src=rd(r/'source.json');control=rd(r/'base-images.json')[host];ref=rd(r/'arm-inputs.json');foreign=rd(r/'previous-inputs.json');images={}
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    for tag in ('base','entry','records'):
        if tag!='base':
            patch=r/(tag+'.patch');assert sha(patch.read_bytes())==src[tag]['sha256'];run('git','-C',base,'apply','--index',patch);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={s:sha(sp.check_output(['ar','p',lib,s])) for s in get('ar','t',lib).splitlines()}
        if tag=='base':original=objs
        diff=sorted(s for s,h in objs.items() if original[s]!=h);assert objs.keys()==original.keys() and diff==(['RISCVInstPrinter.c.o'] if tag!='base' else []),(tag,diff)
        link(r,w,base,lib,flags,tag,save);images[tag]=dict(archive=sha(lib.read_bytes()),api=sha((w/('api-'+tag)).read_bytes()),changed=diff)
        if tag=='base':assert all(images[tag][k]==control[k] for k in ('archive','api'))
        run('clang','-shared','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    from public_samples import check_public
    check_public(r,w,base,cases,save,host)
    save('complete',dict(complete=True,isa=host,source=src,images=images))
