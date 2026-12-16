"""Real SDK client. Compare byte output and errors, including reverse decode order."""
import ctypes as c
import hashlib, json, os, sys
from pathlib import Path
from time import perf_counter_ns, process_time_ns
lib, folder = map(Path, sys.argv[1:3])
repeats = int(sys.argv[3])
reverse = int(sys.argv[4])
nd = c.CDLL(str(lib.resolve()))
p, b, u, i = c.c_void_p, c.c_char_p, c.c_uint64, c.c_int

def api(name, returns, *args):
    f = getattr(nd, 'neverd_'+name)
    f.restype, f.argtypes = returns, args
    return f

make = api("session_create", p)
destroy = api("session_destroy", None, p)
error = api("last_error", p, p)
load = api("session_load", i, p, b)
entry_addr = api("session_entry_addr", u, p)
count = api("func_count", i, p)
release = api("free_string", None, p)
disassemble = api("disasm_json_ex", p, p, u, i, c.c_uint)
legacy = api("disasm_json", p, p, u, i)
def take(ptr):
    assert ptr
    try: return c.string_at(ptr)
    finally: release(ptr)
def read(addr, extent, flag):
    return take(disassemble(session,addr,extent,flag))

sha=lambda v:hashlib.sha256(v).hexdigest()
records,timings,first={},{},{}
def order(items): return list(items)[::-1 if reverse else 1]
if Path('/proc/self/maps').exists():
    maps=Path('/proc/self/maps').read_text()
    assert str(lib.resolve()) in maps
samples=json.loads((folder/'samples.json').read_bytes())
for name,sample in order(samples.items()):
    session=make()
    assert session
    try:
        assert load(session,os.fsencode(folder/(name+sample["extension"])))==1,take(error(session))
        entry=entry_addr(session)
        probe=sample.get("starts",[entry])
        assert probe[0]
        cpu0,wall0=process_time_ns(),perf_counter_ns()
        blob=read(probe[0],160,0)
        first[name]=[process_time_ns()-cpu0,perf_counter_ns()-wall0,len(blob)]
        record={'entry':entry,'functions':count(session),'first':sha(blob)}
        spans=[(address,160)for address in probe]
        short=list(sample.get("short_starts",()))
        if sample.get("check_entry"):short.append(entry)
        if sample.get("foreign") and not json.loads(blob):
            spans=[(sample["text_address"],160)]
        flags=range(8) if not repeats else (0,1,4,7)
        for flag in order(flags):
            result={}
            for addr,extent in order([*spans,*((a,160) for a in short)]):
                data=read(addr,extent,flag)
                message=take(error(session))
                rows=json.loads(data)
                assert isinstance(rows,list) and len(rows)<=extent
                if not sample.get("foreign"):
                    assert rows and int(rows[0]['addr'],0)==addr
                assert all(len(v["bytes"])==v["size"]*2 and list(v)==sorted(v) for v in rows)
                if flag==0:
                    assert data==take(legacy(session,addr,extent))
                result[str(addr)]={'rows':len(rows),'size':len(data),'error':sha(message),'sha256':sha(data),
                                  'legacy':sum(v['bytes'].startswith('660f') for v in rows),
                                  'evex':sum(v['bytes'].startswith('62') for v in rows)}
            record[str(flag)]=result
            if not repeats:continue
            if not sum(result[str(addr)]['rows'] for addr,_ in spans): continue
            # Alternate page order between paired blocks, not within a group.
            selected=order(spans)
            calls=repeats if len(spans)>1 else 4*repeats
            cpu0,wall0=process_time_ns(),perf_counter_ns()
            volume=sum(len(read(addr,n,flag)) for _ in range(calls) for addr,n in selected)
            elapsed=[process_time_ns()-cpu0,perf_counter_ns()-wall0,volume]
            assert volume==calls*sum(result[str(addr)]['size'] for addr,_ in spans)
            timings[f'{name}/{flag}']=elapsed
        if not repeats:
            extra={}
            for n in order((1,2,17,257)):
                for mask in order((0,3,7,0x80000007)):
                    data=read(probe[0],n,mask)
                    extra[f'{n}/{mask}']=[sha(data),sha(take(error(session))),len(json.loads(data))]
            for address in (0,2**64-1):
                data=read(address,1,7)
                extra[str(address)]=[sha(data),sha(take(error(session)))]
            record['boundaries']=extra
        records[name]=record
    finally:destroy(session)
print(json.dumps(dict(records=records,timing=timings,first=first),sort_keys=True))
