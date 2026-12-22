"""Measure SDK calls, including allocation, ABI round trip, copy and release."""
import ctypes as c
import hashlib
import json
import os
from pathlib import Path
import sys
from time import perf_counter_ns, process_time_ns

lib, folder = map(Path, sys.argv[1:3])
mode = sys.argv[3] if len(sys.argv)>3 else 'verify'
plan = json.loads(Path(sys.argv[4]).read_bytes()) if len(sys.argv)>4 else {}
nd = c.CDLL(str(lib.resolve()))
p, b, u, i = c.c_void_p, c.c_char_p, c.c_uint64, c.c_int

def api(name, returns, *args):
    f = getattr(nd, 'neverd_' + name)
    f.restype, f.argtypes = returns, args
    return f

make = api('session_create', p)
destroy = api('session_destroy', None, p)
last_error = api('last_error', p, p)
load = api('session_load', i, p, b)
entry_addr = api('session_entry_addr', u, p)
func_count = api('func_count', i, p)
func_entry = api('func_entry', u, p, i)
release = api('free_string', None, p)
disassemble = api('disasm_json_ex', p, p, u, i, c.c_uint)
page = api('function_disasm_json',p,p,u,u,i,c.c_uint)
ir = api('instruction_ir_json',p,p,u,u)

def take(ptr):
    if not ptr:return None
    try:return c.string_at(ptr)
    finally:release(ptr)

def error():
    return (take(last_error(session)) or b'').decode('utf-8','replace')

def dig(data):
    return hashlib.sha256(data).hexdigest()

stack=api('stack_frame_json',p,p,u,b)
def hash_bytes(data):
 return {'bytes':len(data),'sha':dig(data)}
def full_function(addr):
 global session
 session=make()
 try:
    assert load(session,os.fsencode(folder/'putty-amd64.exe'))==1,error()
    token=0
    pages=[];pcs=[]
    for n in range(12):
      raw=take(page(session,addr,token,1024,7))
      assert raw,error()
      v=json.loads(raw)
      pages.append(hash_bytes(raw))
      pcs.extend(z['addr'] for z in v['instructions'])
      if not v.get('next_address'):break
      nx=int(str(v['next_address']),0)
      if not nx:break
      assert token<nx
      token=nx
    else:raise ValueError('no end')
    frame=take(stack(session,addr,b'{}'))
    zz={}
    for q in {addr,*(int(pc,0)for pc in pcs[::100]),0x14001526c,0x140017c35,0x140018349}:
        r=take(ir(session,addr,q))
        zz[hex(q)]=hash_bytes(r)if r else error()
    assert frame and pcs and addr in [int(v,0)for v in pcs]
    return dict(pages=pages,count=len(pcs),frame=hash_bytes(frame),insn=zz)
 finally:destroy(session)

if mode=='full':
 print(json.dumps({hex(addr):full_function(addr) for addr in [0x140015080,0x140001160]},sort_keys=True))
 sys.exit()

records, timings, first, sizes = {}, {}, {}, {}
phase=mode.startswith('probe')
only_pages=mode.startswith('pages')
verify='verify' in mode
def run(key,func,args):
    if not args:return
    def loop(n):
        size=0
        for _ in range(n):
            for a in args:
                data=take(func(*a))
                assert data is not None, (key,a,error())
                size+=len(data)
        return size
    expected=loop(1)
    if key in plan:reps=plan[key]
    elif plan and not phase:return
    else:reps=1
    if mode in ('cal','pagescal','probe-cal'):
        while True:
            t=process_time_ns()
            loop(reps)
            dt=process_time_ns()-t
            if dt>1000000 or reps>=1024:break
            reps*=2
        reps=max(2,min(4096,round(12000000*reps/max(dt,1))))
    cpu,wall=process_time_ns(),perf_counter_ns()
    size=loop(reps)
    wall,cpu=perf_counter_ns()-wall,process_time_ns()-cpu
    assert size==expected*reps and size>0
    timings[key]=[cpu,wall,size,reps]
    sizes[key]=[expected,len(args)]
def facts(data):
    err=error()
    if data is None:return dict(error=err,null=True)
    obj=json.loads(data)
    rows=obj if isinstance(obj,list) else obj.get('instructions',obj.get('occurrences',[]))
    return dict(error=err,bytes=len(data),sha256=dig(data),rows=len(rows),
                widths=sum('operand_bits' in row for row in rows),refs=sum(len(row.get('refs',())) for row in rows),
                stack=sum('sp' in row for row in rows))
def read(func,args):
    t0,t1=process_time_ns(),perf_counter_ns()
    data=take(func(*args))
    t1,t0=perf_counter_ns()-t1,process_time_ns()-t0
    return data,[t0,t1]
targets={'arm64-ls':0x46c0,'arm-ls':0x25ac,'mips64el-ls':0x15ed0,
         'ppc64el-ls':0x49f8,'riscv64-ls':0xe708,'libmvec-amd64':0x72d0,
         'openblas-i386-core2':0x88f8c0,'openblas-i386-nehalem':0x8bb8f0}
samples=json.loads((folder/'samples.json').read_bytes())
for name,sample in samples.items():
    if os.getenv('ONLY') and name not in os.environ['ONLY'].split(','):continue
    session=make()
    assert session
    try:
        assert load(session,os.fsencode(folder/(name+sample['extension'])))==1,(name,error())
        entry=entry_addr(session)
        starts=sample.get('starts',[entry])
        count=func_count(session)
        record=dict(entry=entry,functions=count)
        if only_pages:
            addr=targets.get(name,entry)
            if not addr and count>0:addr=func_entry(session,count//2)
            if not addr:
                records[name]=record
                continue
            record['address']=addr
            args=(session,addr,0,2048,7)
            data,first[name]=read(page,args)
            record['first']=facts(data)
            if data:
                rows=json.loads(data)['instructions']
                for flags in (range(8) if verify else (0,7)):
                    a=(session,addr,0,2048,flags)
                    record[str(flags)]=facts(take(page(*a)))
                    if verify:
                        for limit in [0,1,3,4096]:
                            record[f'{flags}/limit{limit}']=facts(take(page(session,addr,0,limit,flags)))
                        if rows:
                            record[f'{flags}/cursor']=facts(take(page(session,addr,int(rows[-1]['addr'],0),2,flags)))
                    elif rows:run(f'{name}/page/{flags}',page,[a])
                if verify:
                    for row in rows[:4]:
                        record['ir/'+row['addr']]=facts(take(ir(session,addr,int(row['addr'],0))))
            else:assert record['first']['error'],name
        else:
            other=name.endswith('-ls')
            short=list(sample.get('short_starts',()))
            if sample.get('check_entry'):
                if other and entry and entry not in starts:starts=[entry,*starts]
                else:short.append(entry)
            flags_set=range(8) if verify else (0,1,4,7) if not other else (0,7)
            data,first[name]=read(disassemble,(session,starts[0],160,7))
            assert data is not None,(name,error())
            if not phase:record['first']=facts(data)
            for flags in flags_set:
                spans=[(session,address,160,flags) for address in starts]
                if not phase:
                    rr={}
                    for address in starts+(short if verify else []):
                        data=take(disassemble(session,address,160,flags))
                        assert data is not None,(name,hex(address),error())
                        rows=json.loads(data)
                        assert len(rows)<=160 and (rows or other),(name,hex(address),error())
                        assert not rows or int(rows[0]['addr'],0)==address,(name,hex(address),rows[0])
                        assert all(len(r['bytes'])==r['size']*2 for r in rows)
                        if not other and flags&4:assert all('operand_bits' in r for r in rows)
                        if flags&2:assert all('sp' in r for r in rows)
                        rr[str(address)]=facts(data)
                    if not other:assert sum(x['rows'] for x in rr.values())>=20,(name,rr)
                    record[str(flags)]=rr
                    if verify:
                        for address,extent in [(starts[0],1),(starts[-1],2048),(0xffffffffffffffff,3)]:
                            record[f'{flags}/{address}/{extent}']=facts(take(disassemble(session,address,extent,flags)))
                if not verify:run(f'{name}/raw/{flags}',disassemble,spans)
            if not verify and name in ('openblas-i386-core2','avcodec-pe32','putty-amd64','libmvec-amd64'):
                run(name+'/single/7',disassemble,[(session,a,1,7) for a in starts])
        records[name]=record
    finally:
        destroy(session)
print(json.dumps(dict(records=records,timing=timings,first=first,sizes=sizes),sort_keys=True))
