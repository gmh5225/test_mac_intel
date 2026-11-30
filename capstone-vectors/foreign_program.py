"""Run public foreign iterators in natural binaries with A/A controls on a common executable inode."""
import hashlib,io,json,math,os,platform,random,subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
def compare(r,w,save):
    target=FixedProgram(w,'foreign',save);tags=[s+c for s in ('base', 'uniform', 'scoped')for c in ('','-copy')]
    results={};fingerprints={}
    for sample in [s for s in json.loads((r/'training.json').read_bytes()) if s['arch']=='riscv64']:
        arch=sample['arch'];mode='aarch64'if arch=='arm64'else arch
        deb=w/(arch+'.deb');sp.run(['curl','-fsSL','--retry','3','--max-time','120',sample['url'],'-o',deb],check=True)
        assert hashlib.sha256(deb.read_bytes()).hexdigest()==sample['package_sha256']
        manifest=json.loads((r/'riscv-programs.json').read_bytes())
        if arch=='riscv64':assert manifest['package_sha256']==sample['package_sha256']
        for program in (manifest['programs'] if arch=='riscv64' else ('ls',)):
            label=arch if program=='ls' else arch+'-'+program
            data=deb_binary(deb,program);elf=ELFFile(io.BytesIO(data));sec=elf.get_section_by_name('.text');raw=sec.data();p=w/(label+'.text');p.write_bytes(raw)
            fingerprints[label]=dict(binary=hashlib.sha256(data).hexdigest(),text=hashlib.sha256(raw).hexdigest(),address=sec['sh_addr'],bytes=len(raw),package=sample['package_sha256'])
            if arch=='riscv64':
                row=manifest['programs'][program]
                assert hashlib.sha256(data).hexdigest()==row['elf_sha256'] and hashlib.sha256(raw).hexdigest()==row['section_sha256']
            for output in range(3):
                def visit(t,n):
                    exe=target.select(t);args=['setarch',platform.machine(),'-R',exe,mode,p,str(output),str(n),str(sec['sh_addr'])]
                    return list(map(int,sp.check_output(args,text=True).split()))
                first=visit('base',1);assert first[0]>0 and first[2]>0
                n=max(1,math.ceil(12e6/first[0]));truth=visit('base',n)[2:];rows=[];rng=random.Random('dedicated RISC-V '+label+str(output)+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID'])
                for _ in range(23):
                    rng.shuffle(tags);block={}
                    for t in tags+tags[::-1]:
                        v=visit(t,n);assert v[2:]==truth and min(v[:2])>0
                        x=block.setdefault(t,[0,0]);x[0]+=v[0];x[1]+=v[1]
                    rows.append(block)
                results[label+'/'+str(output)]=dict(reps=n,truth=truth,one=first[2:],blocks=rows)
                save('foreign-times',results)
        deb.unlink()
    assert len(results)==24 and len(fingerprints)==8;save('foreign-fixtures',fingerprints)
