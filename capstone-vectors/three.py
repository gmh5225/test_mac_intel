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
        diff=sorted(s for s,h in objs.items() if original.get(s)!=h)
        added={'MCInstStorage.c.o'} if tag=='records' and host=='x86_64' else set()
        assert objs.keys()==original.keys()|added
        expected=(['RISCVInstPrinter.c.o'] if tag!='base' else [])+(['cs.c.o'] if added else [])
        assert diff==sorted(expected+list(added)),(tag,diff)
        assert ('MCInstStorage.c.o' in original)==(host=='aarch64')
        if tag=='records' and host=='aarch64':assert list(objs)==list(original)
        link(r,w,base,lib,flags,tag,save);images[tag]=dict(archive=sha(lib.read_bytes()),api=sha((w/('api-'+tag)).read_bytes()),changed=diff)
        if tag=='base':assert all(images[tag][k]==control[k] for k in ('archive','api'))
        run('clang','-shared','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    # The existing binaries and public modules above are the unmodified timing images.
    # Poison only the otherwise uninitialized operand slots in two separate diagnostic modules.
    storage=base/'MCInstStorage.c';original=storage.read_text()
    needle='MCInst_InitStorage(inst, arch, false);'
    assert original.count(needle)==1
    for value in (0xa5,0x5a):
        storage.write_text(original.replace(needle,needle+'\n\tmemset(&inst->Operands[1], '+str(value)+', sizeof(inst->Operands) - sizeof(inst->Operands[0]));'))
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        run('clang','-shared','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/('poison-'+str(value)+'.so'))
    storage.write_text(original)
    from public_samples import check_public
    check_public(r,w,base,cases,save,host)
    save('complete',dict(complete=True,isa=host,source=src,images=images))
