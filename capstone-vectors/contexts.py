"""Count self instructions and inclusive call costs without modifying the timed executable."""
from pathlib import Path
from collections import Counter, defaultdict
import hashlib,json,os,platform,subprocess as sp

boundaries={'X86_disasmIterText','tryOutput64','tryOutput32','X86_decodeOutputMiss64','X86_decodeOutputMiss32','cs_decode_full_insn','cs_decode_full_insn_body','cs_disasm_iter','X86_getInstruction','decodeInstructionFull','decodeInstructionScan','readOperands','X86_reg_access','cs_regs_access','iced_run'}
def symbol(name):
    return name.split("'")[0]
def watch(name):
    return symbol(name) in boundaries or 'strlen' in name or symbol(name).startswith(('writeVex','writePacked','X86_writeVector','X86_writeVex')) or 'decode_out_ptr' in symbol(name)

def parse(path):
    own=Counter()
    edges=defaultdict(Counter)
    columns={}
    current,target,kind='','',''
    calls=0
    for line in path.read_text().splitlines():
        if line.startswith('events:'):
            columns={k:i for i,k in enumerate(line.split()[1:])}
            assert 'Ir' in columns
        elif line.startswith('fn='):
            current=line[3:]
        elif line.startswith('cfn='):
            target=line[4:]
        elif line.startswith('calls='):
            calls=int(line[6:].split()[0])
            kind='call'
        elif line.startswith(('jump=','jcnd=')):
            kind='jump'
        elif line and line[0].isdigit():
            values=[int(x) for x in line.split()[1:]]
            ir=values[columns['Ir']] if len(values)>columns['Ir'] else 0
            if kind=='call':
                if watch(current) or watch(target):
                    z=edges[current+' -> '+target];z['calls']+=calls;z['inclusive_Ir']+=ir
            elif kind!='jump':
                own[current]+=ir
            kind=''
        elif line.startswith('totals:'):
            total=int(line.split()[1+columns['Ir']])
    assert not kind and sum(own.values())==total
    return own,edges,total

def compare(one,two,n):
    a,ae,ta=one;b,be,tb=two
    diff={name:b[name]-a[name] for name in a.keys()|b.keys()}
    assert sum(diff.values())==tb-ta and n>0
    byname=Counter()
    for name,value in diff.items():byname[symbol(name)]+=value
    focused={}
    for name in ae.keys()|be.keys():
        x,y=ae.get(name,{}),be.get(name,{})
        row={k:y.get(k,0)-x.get(k,0) for k in ('calls','inclusive_Ir')}
        if row['calls'] or row['inclusive_Ir']:focused[name]=row
    return dict(records=n,instructions=tb-ta,exclusive_by_function=dict(byname.most_common(50)),
                exclusive_by_context={k:v for k,v in diff.items() if v and watch(k)},boundaries=focused)

def collect(root,w,exe,save,cases):
    isa=platform.machine()
    anchor=json.loads((root/'program-hashes.json').read_bytes())[isa]['base']
    assert hashlib.sha256(exe.read_bytes()).hexdigest()==anchor
    so=w/'epoch.so'
    sp.run(['clang','-std=c11','-O2','-fPIC','-shared',root/'epoch.c','-ldl','-o',so],check=True)
    rows={}
    for fixture in ('openssl-ifma','libmvec-amd64','putty-32-0.85'):
        for mode in (1,2):
            key=fixture+'/'+str(mode)
            _,raw,ix,bits=cases[key]
            for api in ('private','capstone','fast'):
                epochs=[];oracles=[]
                for reps in (1,2):
                    args=[exe,api,str(mode),str(reps),raw,ix,bits]
                    expected=list(map(int,sp.check_output(args,text=True).split()))[2:]
                    pf=w/'context.profile'
                    q=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no',
                              '--compress-strings=no','--compress-pos=no','--separate-callers=4','--callgrind-out-file='+str(pf),*args],
                             text=True,capture_output=True,env=dict(os.environ,LD_PRELOAD=str(so)),timeout=450)
                    assert q.returncode==0 and q.stderr.count('decoder-profile-edges=2')==1 and list(map(int,q.stdout.split()))[2:]==expected
                    epochs.append(parse(pf.with_suffix('.profile.1')));oracles.append(expected)
                    pf.unlink();pf.with_suffix('.profile.1').unlink()
                assert oracles[1][0]==2*oracles[0][0]
                row=compare(*epochs,oracles[0][0]);row['oracle']=oracles[0]
                rows[api+'/'+key]=row
                save('route-costs',rows)
    assert len(rows)==18
    save('complete',dict(complete=True,isa=isa,program=anchor,rows=len(rows)))

