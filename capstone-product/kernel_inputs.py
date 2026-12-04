"""Build Arm KleidiAI assembler samples and verify the linked .text byte streams."""
from pathlib import Path
import hashlib,json,os,shutil,subprocess as sp
def prepare(root,tmp,command):
    m=json.loads((root/'arm-kernels.json').read_bytes());assert m['complete'] and m['upstream']=='ARM-software/kleidiai'
    dest=tmp/'arm-kernel-inputs';dest.mkdir()
    tools={}
    for name in ('clang','llvm-nm','ld.lld','llvm-objcopy'):
        tools[name]=shutil.which(name+'-18') or shutil.which(name)
        assert tools[name],name
    cases=[]
    for name,record in m['kernels'].items():
        path=record['path'];assert path.startswith('kai/ukernels/') and path.endswith('_asm.S')
        raw=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','140','https://raw.githubusercontent.com/'+m['upstream']+'/'+m['revision']+'/'+path])
        assert hashlib.sha256(raw).hexdigest()==record['source_sha256'] and hashlib.sha1(f'blob {len(raw)}\0'.encode()+raw).hexdigest()==record['blob']
        source=dest/Path(path).name;source.write_bytes(raw);obj=dest/(name+'.o');exe=dest/(name+'.elf');text=dest/(name+'.text')
        command([tools['clang'],'-target','aarch64-linux-gnu','-march=armv9-a+sme2','-c',source,'-o',obj],'assemble-'+name)
        defined=sp.check_output([tools['llvm-nm'],'--defined-only','--extern-only','--format=posix',obj],text=True)
        functions=[l.split()[0] for l in defined.splitlines() if l.split()[1:2]==['T']]
        assert functions==record['functions'] and not sp.check_output([tools['llvm-nm'],'--undefined-only',obj],text=True).strip()
        command([tools['ld.lld'],'-m','aarch64elf','-Ttext=0x400000','-e',functions[0],obj,'-o',exe],'link-'+name)
        command([tools['llvm-objcopy'],'--dump-section=.text='+str(text),exe],'extract-'+name)
        enc=text.read_bytes();assert len(enc)==record['size'] and hashlib.sha256(enc).hexdigest()==record['text_sha256']
        ranges=dest/(name+'.tsv');ranges.write_text(f'0 {len(enc)} {0x400000}\n')
        cases.append(dict(name=name,selector=0,path=str(text),intervals=str(ranges),text_sha256=record['text_sha256']))
        for f in (source,obj,exe):f.unlink()
    assert len(cases)==6
    return cases

