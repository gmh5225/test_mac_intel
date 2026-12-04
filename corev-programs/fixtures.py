from collections import Counter
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,re,subprocess as sp,sys
from elftools.elf.elffile import ELFFile

revision='09c2ed8c3b7008c95d08b038de4a3f6dc103ed70'
sources={'src/edn/libedn.c':'b31a1da86dc9d4cfd1af48348adc2b01fbf2a2af',
         'src/matmult-int/matmult-int.c':'c5189448dc683e29397a4367a8e65a46b247f528',
         'support/support.h':'b68b81e66f162629c8d0fe155a321c841a1ccc5e',
         'support/beebsc.h':'81c91630613b2a3a87dd8b5699afae3478c15b55'}
prefix='riscv64-unknown-elf-'
def get(*a):return sp.check_output(a,text=True).strip()
def sha(b):return hashlib.sha256(b).hexdigest()
out=Path(sys.argv[1])
results={'complete':False,'git_revision':revision,'sources':{},'programs':{},'native_checks':{}}
with TemporaryDirectory() as tmp:
    d=Path(tmp)
    results['packages']={n:get('dpkg-query','-W','-f=${Version}',n) for n in ('gcc','gcc-riscv64-unknown-elf','binutils-riscv64-unknown-elf','picolibc-riscv64-unknown-elf')}
    for path,blob in sources.items():
        f=d/Path(path).name
        sp.run(['curl','--retry','4','--retry-all-errors','-fsSL','--max-time','90','https://raw.githubusercontent.com/embench/embench-iot/'+revision+'/'+path,'-o',f],check=True)
        data=f.read_bytes();assert hashlib.sha1(b'blob '+str(len(data)).encode()+b'\0'+data).hexdigest()==blob
        results['sources'][path]=dict(blob=blob,sha256=sha(data))
    (d/'native.c').write_text('void initialise_benchmark(void); int benchmark(void); int verify_benchmark(int);\nint main(void){initialise_benchmark();return !verify_benchmark(benchmark());}\n')
    headers=Path('/usr/lib/picolibc/riscv64-unknown-elf/include')
    assert (headers/'string.h').is_file()
    for source in ('libedn.c','matmult-int.c'):
        opts=['-O2','-DGLOBAL_SCALE_FACTOR=1','-I',d]
        sp.run(['gcc',*opts,d/source,d/'native.c','-o',d/'native'],check=True)
        sp.run([d/'native'],check=True);results['native_checks'][source]=True
        for isa in ('rv32imc','rv32imc_xcvmac'):
            obj=d/(source+'-'+isa+'.o')
            args=[prefix+'gcc',*opts,'-isystem',headers,'-ffunction-sections','-mabi=ilp32','-march='+isa,'-c',d/source,'-o',obj]
            sp.run(args,check=True)
            asm=get(prefix+'objdump','-d','-M','no-aliases',obj)
            decoded={};section=None
            for line in asm.splitlines():
                m=re.fullmatch(r'Disassembly of section (.+):',line)
                if m:section=m[1];continue
                m=re.match(r'^\s*([a-f0-9]+):\s+([a-f0-9]{4}|[a-f0-9]{8})\s+(\S+)',line)
                if m and section:
                    loc=int(m[1],16);bits=bytes.fromhex(m[2])[::-1]
                    assert (section,loc) not in decoded
                    decoded[section,loc]=(bits,m[3])
            funcs=[];counts=Counter()
            with obj.open('rb') as h:
                elf=ELFFile(h);assert elf['e_type']=='ET_REL' and elf['e_machine']=='EM_RISCV' and elf.little_endian and elf.elfclass==32
                for s in elf.get_section_by_name('.symtab').iter_symbols():
                    if s['st_info']['type']!='STT_FUNC' or not s['st_size']:continue
                    sec=elf.get_section(s['st_shndx']);assert sec['sh_flags']&4
                    start=s['st_value'];end=start+s['st_size'];data=sec.data()[start:end]
                    loc=start;vendor=[];words=0
                    while loc<end:
                        raw,name=decoded[sec.name,loc]
                        assert raw==data[loc-start:loc-start+len(raw)] and len(raw) in (2,4) and not name.startswith('.'),(sec.name,loc,name)
                        if name.startswith('cv.'):
                            vendor.append(dict(offset=loc-start,mnemonic=name,bytes=raw.hex()));counts[name]+=1
                        words+=1;loc+=len(raw)
                    assert loc==end
                    funcs.append(dict(name=s.name,section=sec.name,address=start,code=data.hex(),words=words,vendor=vendor))
            assert funcs and (sum(counts.values())>0)==(isa.endswith('xcvmac')),(source,isa,counts)
            key=source+'/'+isa;results['programs'][key]=dict(isa=isa,object_hash=sha(obj.read_bytes()),functions=funcs,vendor=dict(counts))
            print(key,len(funcs),sum(v['words'] for v in funcs),dict(counts),flush=True)
    results['complete']=True
    results['removed_bytes']=sum(f.stat().st_size for f in d.rglob('*') if f.is_file())
out.mkdir(exist_ok=True)
(out/'panel.json').write_text(json.dumps(results,indent=2)+'\n')

