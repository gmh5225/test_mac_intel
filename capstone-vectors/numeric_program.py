"""Time numeric output only across implementations that agree on its spelling and typed data."""
from pathlib import Path
import hashlib,io,json,math,os,platform,random,subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
def compare_numeric(r,w,save):
    spec=json.loads((r/'register-programs.json').read_bytes());fixture=w/'registers.deb'
    sp.run(['curl','-fsSL','--retry','3','--max-time','120',spec['url'],'-o',fixture],check=True)
    sha=lambda b:hashlib.sha256(b).hexdigest();assert sha(fixture.read_bytes())==spec['package_sha256']
    subject=FixedProgram(w,'numeric',save);sizes={};timings={}
    tags=[s+c for s in ('separate','tokens','direct')for c in ('','-copy')]
    try:
        for name,row in spec['programs'].items():
            elf=deb_binary(fixture,name);assert sha(elf)==row['elf_sha256']
            sec=ELFFile(io.BytesIO(elf)).get_section_by_name('.text');data=sec.data();assert sha(data)==row['section_sha256'] and len(data)==row['bytes']
            addr=str(sec['sh_addr']);path=w/('riscv-numeric-'+name);path.write_bytes(data)
            sizes[name]=dict(elf=sha(elf),text=sha(data),address=addr,bytes=len(data))
            for mode in (1,2):
                def run(tag,n):
                    image=subject.select(tag)
                    return list(map(int,sp.check_output(['setarch',platform.machine(),'-R',image,'riscv64',path,str(mode),str(n),addr],text=True).split()))
                probe={k:run(k,1)for k in ['base',*tags]};truth=probe['separate'][2:]
                assert all(probe[k][2:]==truth for k in tags)
                assert probe['base'][2:5]==truth[:3] and probe['base'][5]!=truth[3],(name,mode,probe['base'],truth)
                n=max(1,math.ceil(7e6/min(probe[k][0]for k in tags)));check=run('separate',n)[2:];blocks=[]
                rng=random.Random(os.environ['GITHUB_RUN_ID']+' RISC-V numeric '+name+str(mode))
                for _ in range(17):
                    rng.shuffle(tags);block={}
                    for tag in tags+tags[::-1]:
                        sample=run(tag,n);assert sample[2:]==check
                        v=block.setdefault(tag,[0,0]);v[0]+=sample[0];v[1]+=sample[1]
                    blocks.append(block)
                timings[name+'/'+str(mode)]=dict(reps=n,oracle=truth,published=probe['base'][2:],blocks=blocks)
                save('numeric-timings',timings)
            path.unlink()
    finally:fixture.unlink(missing_ok=True)
    assert len(sizes)==4 and len(timings)==8;save('numeric-fixtures',sizes)

