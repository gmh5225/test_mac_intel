import json
import subprocess as sp

def link(r,w,base,lib,flags,stage):
    sp.run(['clang','-O2','-std=c11','-I',base,'-I',base/'include','-c',r/'count-ties.c','-o',w/'count-ties.o'],check=True)
    sp.run(['clang++','-O3','-std=c++17','-I',base/'include','-c',r/'split-timing.cpp','-o',w/'tie-driver.o'],check=True)
    sp.run(['clang++',w/'tie-driver.o',w/'count-ties.o','-Wl,--wrap=MCInst_opIsTied,--wrap=MCInst_opIsTying',lib,*flags,'-o',w/('tie-count-'+stage)],check=True)

def compare(r,w,stages,save):
    baseline=json.loads((r/'census.json').read_bytes())
    cases={}
    for arch,fixture in baseline['fixtures'].items():
        for output in range(3):
            case=arch+'/'+str(output)
            cases[case]={}
            for stage in stages:
                values=[]
                for reps in (1,2):
                    args=['aarch64' if arch=='arm64' else arch,w/(arch+'-ls.text'),str(output),str(reps),str(fixture['address'])]
                    natural=sp.check_output([w/('foreign-'+stage),*args],text=True).split()[2:]
                    proc=sp.run([w/('tie-count-'+stage),*args],text=True,capture_output=True,check=True)
                    assert proc.stdout.split()[2:]==natural==baseline['cases'][case]['checks'][reps-1]
                    total=[0]*4
                    for line in proc.stderr.splitlines():
                        name,pc,kind,*counts=line.split()
                        assert name=='TIE' and len(counts)==4 and int(kind) in (0,1)
                        total=[a+int(b) for a,b in zip(total,counts)]
                    values.append(total)
                cases[case][stage]=[b-a for a,b in zip(*values)]
            base=cases[case]['base'];new=cases[case]['access']
            assert base==baseline['cases'][case]['totals'],case
            assert base[1:]==new[1:] and 0<=new[0]<=base[0],(case,cases[case])
            if arch!='riscv64':assert base==new,(case,base,new)
            if output==2 and arch=='riscv64':
                assert new[0]<base[0],(case,cases[case])
    save('operand-tie-counts',cases)
