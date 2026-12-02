from pathlib import Path
import hashlib,json,platform,subprocess as sp
def group(r,w,src,build,lib,ice_lib,flags,save,m,cases):
    get=lambda *a:sp.check_output(a,text=True).strip()
    target=json.loads((r/'qualified-bmi.json').read_bytes())
    patch=r/'qualified-bmi.patch';assert hashlib.sha256(patch.read_bytes()).hexdigest()==target['sha256']
    get('git','-C',src,'apply','--index',patch)
    assert get('git','-C',src,'write-tree')==target['tree']
    def buildlib():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    buildlib()
    expected=json.loads((r/'route-oracle.json').read_bytes())[platform.machine()]
    assert hashlib.sha256(lib.read_bytes()).hexdigest()==expected['archive']
    plain=w/'plain';get('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',plain)
    assert hashlib.sha256(plain.read_bytes()).hexdigest()==expected['score']
    policies=src/'arch/X86/X86OutputOptions.h';part=policies.read_text()
    define='#define X86_OUTPUT_UNSUPPORTED(handle, mode_mismatch)'
    assert part.count(define)==1
    part=part.replace(define,'#define X86_ORIGINAL_OUTPUT_UNSUPPORTED(handle, mode_mismatch)')
    end=part.rindex('#endif')
    part=part[:end]+'''extern bool guard_visit(const char *, unsigned, bool);
#define X86_OUTPUT_UNSUPPORTED(handle, mismatch) \\
    guard_visit(__func__, __LINE__, X86_ORIGINAL_OUTPUT_UNSUPPORTED(handle, mismatch))
'''+part[end:]
    policies.write_text(part)
    core=src/'cs_disasm_internal.h';part=core.read_text()
    line='\tr = decode_insn(handle, *code, *size, insn, &insn_size, scan, false);'
    assert part.count(line)==1
    part=part.replace(line,'\textern void guard_begin(void);\n\textern void guard_end(bool);\n\tguard_begin();\n'+line+'\n\tguard_end(r);');core.write_text(part)
    buildlib()
    get('clang++','-O2','-std=c++17','-c',r/'count.cpp','-o',w/'visit.o')
    tracked=w/'tracked';get('clang++',w/'driver.o',w/'visit.o',lib,ice_lib,*flags,'-o',tracked)
    att=w/'att.o';get('clang++','-O3','-DNDEBUG','-std=c++17','-I',src,'-I',src/'include','-c',r/'att-driver.cpp','-o',att)
    get('clang++',att,w/'visit.o',lib,ice_lib,*flags,'-o',w/'att-tracked')
    get('git','-C',src,'restore','--worktree','--','arch/X86/X86OutputOptions.h','cs_disasm_internal.h')
    buildlib()
    assert hashlib.sha256(lib.read_bytes()).hexdigest()==expected['archive']
    get('clang++',att,lib,ice_lib,*flags,'-o',w/'att-normal')
    observations={}
    for syntax,default,counted in [('intel',plain,tracked),('att',w/'att-normal',w/'att-tracked')]:
        for fixture in ('openssl-ifma','libmvec-amd64','putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libssl3t64-i386','libssl3t64-amd64'):
            for mode in (1,2):
                _,raw,idx,bits=cases[fixture+'/'+str(mode)]
                for role in ('capstone','private'):
                    key='/'.join((syntax,role,fixture,str(mode)));samples=[]
                    for reps in (1,2):
                        args=[role,str(mode),str(reps),raw,idx,bits]
                        norm=list(map(int,get(default,*args).split()))[2:]
                        observed=sp.run([counted,*args],text=True,capture_output=True,check=True)
                        assert list(map(int,observed.stdout.split()))[2:]==norm
                        visits={}
                        for l in observed.stderr.splitlines():
                            tag,n,seq=l.split('\t',2);assert tag=='GUARDS' and seq not in visits
                            visits[seq]=int(n)
                        samples.append((norm,visits))
                    first=samples[0][1];second=samples[1][1];assert set(first)<=set(second)
                    delta={s:n-first.get(s,0) for s,n in second.items() if n!=first.get(s,0)}
                    assert all(n>=0 for n in delta.values())
                    # The score driver counts accepted and rejected instructions separately.
                    total=sum(n for s,n in delta.items() if not s.startswith('unscoped/'))
                    a,b=[z[0] for z in samples]
                    assert total==(b[0]+b[1])-(a[0]+a[1]),(key,total,a,b)
                    observations[key]=dict(paths=delta,records=total,checks=[a,b])
        save('site-visits',observations)
    save('complete',dict(complete=True,source=target,isa=platform.machine(),rows=len(observations),archive=expected['archive']))

