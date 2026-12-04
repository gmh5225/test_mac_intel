"""Keep the cached setter while independently switching just the i386 consumer object."""
from pathlib import Path
from elftools.elf.elffile import ELFFile
from public_clients import link
import hashlib,json,shutil,subprocess as sp
def measure(r,w,src,lib,ice,flags,images,save):
    run=lambda *a:sp.run(a,check=True)
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def state(f):
        with f.open('rb') as stream:
            elf=ELFFile(stream)
            return {s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest() if s['sh_flags']&4 else None] for s in elf.iter_sections() if s['sh_flags']&2}
    member='X86Vex32Output.c.o';direct=w/'direct-consumer'/member
    mix=w/'setter-only';mix.mkdir();mixed=mix/'libcapstone.a';shutil.copyfile(lib,mixed)
    run('ar','rD',mixed,direct);run('ranlib','-D',mixed)
    members=lambda f:sp.check_output(['ar','t',f],text=True).splitlines()
    assert members(mixed)==members(lib)
    hashes=lambda f:{n:hashlib.sha256(sp.check_output(['ar','p',f,n])).hexdigest() for n in members(f)}
    a=hashes(lib);b=hashes(mixed);assert [n for n in a if a[n]!=b[n]]==[member] and b[member]==sha(direct)
    layouts={};refs=json.loads((r/'anchors.json').read_bytes())
    for tag in ['entry','records']:
        assert all(images[tag][s]==refs[tag][s] for s in ('score','att','api','archive'))
    link(r,w,src,mixed,flags,'hybrid',save)
    assert sha(w/'api-hybrid')==sha(w/'api-records')
    for stem,obj in [('score','driver.o'),('att','att.o')]:
        run('clang++',w/obj,mixed,ice,*flags,'-o',w/(stem+'-hybrid'))
        direct=w/(stem+'-entry');hybrid=w/(stem+'-hybrid');live=w/(stem+'-records')
        d=state(direct);h=state(hybrid);l=state(live)
        assert d.keys()==h.keys()==l.keys() and all(h[k][:2]==l[k][:2] for k in h)
        changed=[k for k in h if h[k][2]!=l[k][2]]
        assert changed==['.cs_x86_i386_text'],changed
        layouts[stem]=dict(unchanged_except_consumer=changed,all_loaded_extents_match=True,
            direct_i386=d[changed[0]],hybrid_i386=h[changed[0]],live_i386=l[changed[0]],hashes=[sha(direct),sha(hybrid),sha(live)])
        for suffix in ('','-copy'):
            shutil.copyfile(direct,w/(stem+'-base'+suffix))
        for suffix in ('','-copy'):shutil.copyfile(hybrid,w/(stem+'-entry'+suffix))
    shutil.copyfile(w/'entry.so',w/'base.so')
    run('clang','-shared','-fPIC','-O2','-I',src/'include',r/'export.c','-Wl,--whole-archive',mixed,'-Wl,--no-whole-archive','-lm','-o',w/'entry.so')
    save('hybrid',dict(layouts=layouts,public_control=sha(w/'api-hybrid'),setter_only_archive=sha(mixed),consumer_object=b[member],slots=dict(base='direct',entry='cached setter / direct reader',records='cached setter / cached reader')))

