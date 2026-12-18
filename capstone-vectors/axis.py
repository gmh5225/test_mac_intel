"""No executable edits. Link four existing collector bodies, rotate order. Compare against the unmodified static library."""
from pathlib import Path
import io,json,math,os,random,shlex,subprocess as sp
from hashlib import sha256
from elftools.elf.elffile import ELFFile

def digest(f): return sha256(f.read_bytes()).hexdigest()
def symbols(file,names):
    data={}
    with file.open('rb') as f:
        elf=ELFFile(f)
        for name in names:
            a,=elf.get_section_by_name('.symtab').get_symbol_by_name(name)
            sec=elf.get_section(a['st_shndx'])
            i=a['st_value']-sec['sh_addr']
            buf=sec.data()[i:i+a['st_size']]
            assert len(buf)==a['st_size']>0
            data[name]=[a['st_value'],len(buf),sha256(buf).hexdigest()]
    return data

def compile_c(r,w,base,build,policy):
    cmds=json.loads((build/'compile_commands.json').read_bytes())
    seen={}
    for unit in ['choose','axis0','axis1','axis2','axis3']:
        owner='cs.c' if unit=='choose' else 'arch/X86/X86Mapping.c'
        cmd,=[a for a in cmds if Path(a['file']).resolve()==(base/owner).resolve()]
        args=shlex.split(cmd['command'])
        args[args.index(cmd['file'])]=str(r/(unit+'.c'))
        args[args.index('-o')+1]=str(w/(unit+'.o'))
        args.append('-I'+str(base))
        sp.run(args,cwd=cmd['directory'],check=True)
        seen[unit]=dict(compiler=args,source=digest(r/(unit+'.c')),obj=digest(w/(unit+'.o')))
        if unit!='choose':
            sym='axis_'+unit[-1];v=symbols(w/(unit+'.o'),[sym])[sym]
            assert v[1:]==policy['machine'][int(unit[-1])],(unit,v)
    return seen

def measure(r,w,base,build,lib,drivers,flags,selected,save,get):
    policy=json.loads((r/'axis.json').read_bytes())
    objs=compile_c(r,w,base,build,policy)
    entry_lib=digest(lib)
    sp.run([*drivers,'-DBOUNDED_TEXT_SIZE','-c',r/'axis.cpp','-o',w/'axis.o'],check=True)
    layouts={}
    shared=['X86_reg_access','common_span','cs_regs_access','cs_disasm_iter','X86_disasmIter32']
    names=['axis_'+str(k)for k in range(4)]
    for i,order in enumerate(policy['orders']):
        exe=w/('axis-link-'+str(i))
        sp.run(['clang++',w/'axis.o',w/'choose.o',lib,*flags,*[w/('axis%d.o'%k)for k in order],'-o',exe],check=True)
        sy=symbols(exe,shared+names)
        assert [sy[k][1:]for k in names]==policy['machine']
        assert sy['X86_reg_access'][1:]==policy['machine'][3]
        assert sorted(range(4),key=lambda k:sy[names[k]][0])==order
        layouts[i]=dict(sha=digest(exe),symbols=sy,inode=exe.stat().st_ino)
    for key in shared:
        assert len({tuple(x['symbols'][key])for x in layouts.values()})==1,key
    assert len({min(v['symbols'][k][0]for k in names) for v in layouts.values()})==1
    assert len({v['sha']for v in layouts.values()})==4
    assert digest(lib)==entry_lib
    seed='factor:'+os.environ['GITHUB_RUN_ID']+':'+os.environ['RUNNER_NAME']
    rng=random.Random(seed)
    out=dict(layouts=layouts,policy=policy,seed=seed,objects=objs,lib=entry_lib,
             affinity=sorted(os.sched_getaffinity(0)),cases={})
    assert len(out['affinity'])==1
    running=w/'active-axis'
    def play(key,i,k,n):
        name,side,mode=key.split('/')
        buf,index,bits=selected[name]
        exe=w/('axis-link-'+str(i))
        assert exe.stat().st_ino==layouts[i]['inode']
        running.unlink(missing_ok=True)
        os.link(exe,running)
        vals=list(map(int,get('setarch','x86_64','-R',running,side[0],mode,str(n),buf,index,bits,str(k)).split()))
        assert len(vals)==6 and min(vals[:2])>0
        return vals
    for key in policy['keys']:
        dry=[play(key,i,6,1)for i in range(4)]
        assert all(v[2:]==dry[0][2:] for v in dry)
        reps=max(1,math.ceil(policy['min_ms']*1e6/min(v[0]for v in dry)))
        truth=play(key,0,4,reps)[2:]
        assert truth[:2]==[n*reps for n in dry[0][2:4]]
        out['cases'][key]=dict(checks=dry,one=dry[0][2:],reps=reps,truth=truth,blocks=[])
    save('axis',out)
    for b in range(policy['blocks']):
        keys=list(policy['keys']); rng.shuffle(keys)
        for key in keys:
            rec=out['cases'][key];block=[]
            ids=list(layouts);rng.shuffle(ids)
            for i in ids:
                order=list(range(6));rng.shuffle(order)
                elapsed=[]
                for k in order+order[::-1]:
                    row=play(key,i,k,rec['reps'])
                    assert row[2:]==rec['truth']
                    elapsed.append(row[:2])
                block.append([i,order,elapsed])
            rec['blocks'].append(block)
        if b%5==0: save('axis',out)
    assert all(digest(w/('axis-link-'+str(i)))==v['sha']for i,v in layouts.items())
    assert digest(lib)==entry_lib and sorted(os.sched_getaffinity(0))==out['affinity']
    save('axis',out)
