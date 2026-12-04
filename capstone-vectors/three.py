from pathlib import Path
import hashlib, io, json, subprocess as sp
from elftools.elf.elffile import ELFFile
from public_clients import link
from profile_corpus import deb_binary
from foreign_cost import collect

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    reference=json.loads((r/'matched.json').read_bytes())
    src=json.loads((r/'source.json').read_bytes())
    sha=lambda b:hashlib.sha256(b).hexdigest()
    inputs={};records={}
    for q in json.loads((r/'training.json').read_bytes()):
        arch=q['arch'];deb=w/(arch+'.deb')
        sp.run(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb],check=True)
        assert sha(deb.read_bytes())==q['package_sha256']
        for cmd in (('ls','cat','cp') if arch=='riscv64' else ('ls',)):
            data=deb_binary(deb,cmd);section=ELFFile(io.BytesIO(data)).get_section_by_name('.text')
            raw=section.data();key=arch+'-'+cmd;addr=section['sh_addr']
            records[key]=dict(text=sha(raw),binary=sha(data),bytes=len(raw),address=addr)
            assert records[key]==reference['inputs'][key]
            file=w/key;file.write_bytes(raw);inputs[key]=('aarch64' if arch=='arm64' else arch,file,addr)
        deb.unlink()
    save('inputs',records)
    images={}
    for stage in ('base','entry'):
        if stage=='entry':
            patch=r/'entry.patch';assert sha(patch.read_bytes())==src[stage]['sha256']
            sp.run(['git','-C',base,'apply','--index',patch],check=True)
            sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        assert sp.check_output(['git','-C',base,'write-tree'],text=True).strip()==src[stage]['tree']
        link(r,w,base,lib,flags,stage,save)
        images[stage]={'api':sha((w/('api-'+stage)).read_bytes()),'archive':sha(lib.read_bytes())}
        assert all(reference['images'][stage][k]==v for k,v in images[stage].items())
    collect(r,w,save,inputs)
    save('complete',dict(complete=True,images=images,source=src))
