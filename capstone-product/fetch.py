import io,os,json,sys,hashlib,shutil,subprocess as sp
from pathlib import Path
from elftools.elf.elffile import ELFFile
import corpus
root=Path(__file__).resolve().parent
def get(work):
    work.mkdir(exist_ok=True)
    rd=lambda k:json.loads((root/k).read_bytes())
    files=rd('inputs.json')
    for sample in rd('training.json'):
        arch=sample['arch'];meta=rd('previous-inputs.json')[arch]
        assert meta['package']==sample['package_sha256']
        files[arch+'-ls']=dict(url=sample['url'],package=meta['package'],member='usr/bin/ls',binary=meta['binary'],extension='.elf',text=meta['text'])
    dig=lambda s:hashlib.sha256(s).hexdigest()
    manifest={}
    for name,f in files.items():
        dst=work/(name+f['extension']);tmp=work/(name+'.download')
        if not dst.exists() and name=='openblas-i386-nehalem':
            os.link(work/('openblas-i386-core2'+f['extension']),dst)
        if not dst.exists():
            try:
                sp.run(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','180',f['url'],'-o',tmp],check=True)
                assert dig(tmp.read_bytes())==f.get('package',f['binary'])
                if 'dll' in f:
                    data=sp.check_output([shutil.which('7zz')or '7z','x',tmp,'-so',f['dll']])
                elif 'member' in f:
                    if name.endswith('-ls'):data=corpus.deb_binary(tmp,'ls')
                    else:data=corpus.deb_binary(tmp,name,f['member'])
                else:data=tmp.read_bytes()
                assert dig(data)==f['binary']
                dst.write_bytes(data)
            finally:tmp.unlink(missing_ok=True)
        data=dst.read_bytes()
        assert dig(data)==f['binary']
        if data.startswith(b'MZ'):text=corpus.pe_text(data)
        else:
            sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text')
            assert sec is not None
            text=sec.data()
            if name.endswith('-ls'):
                assert dig(text)==f['text']
                f['text_address']=sec['sh_addr']
                f['starts']=[sec['sh_addr']+offset for offset in (0,512,4096,8192,16384)]
                f['check_entry']=True
            else:assert sec['sh_addr']==f['text_address']
        manifest[name]=dict(binary=dig(data),text=dig(text))
        print(name,len(data),flush=True)
    (work/'samples.json').write_text(json.dumps(files))
    return manifest
if __name__=='__main__':print(get(Path(sys.argv[1])))
