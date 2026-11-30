"""Compare actual Linux x64 objects, then run the saved generated C against a fixed-width host reference."""
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,os,platform,re,shutil,struct,subprocess as sp,sys
p=Path(__file__).resolve().parent
repo,out=map(lambda x:Path(x).resolve(),sys.argv[1:3])
cc=shutil.which(sys.argv[3] if len(sys.argv)>3 else "clang")
assert cc
def sha(b):
    return hashlib.sha256(b).hexdigest()
def call(args,**kw):
    r=sp.run(list(map(str,args)),capture_output=True,timeout=60,**kw)
    if r.returncode:
        raise RuntimeError((args,r.returncode,r.stdout.decode(errors="replace"),r.stderr.decode(errors="replace")))
    return r
def signed32(n):
    return (n + (1<<31))%(1<<32)-(1<<31)
def expected(name,x):
    if name=="AnUnsignedDivisionGuardZeroExtends":
        return signed32(((0xffffffff<<32)|(x & 0xffffffff)) // ((x & 255)+1))
    if name=="AConversionKeepsNoUnreadUpperHalf":
        bits=int.from_bytes(struct.pack("<d",float(x)*float(x*7+3)-float(x)),"little")
        return signed32(bits ^ (bits >> 32))
    nodes=[10,20,30,40,50 if name=="ANodeIsNoShorterString" else 0x5eed1234]
    state=(x|1)&0xffffffff
    acc=0
    for i in range(128):
        state=(state*1103515245+12345)&0xffffffff
        acc+=nodes[min((state>>4)&7,4)]
        acc^=acc>>5
    return signed32(acc)
cfg=json.loads((p/"inputs.json").read_bytes())
head=call(["git","-C",repo,"rev-parse","HEAD"]).stdout.decode().strip()
assert head==cfg["head"]
host=["-arch","x86_64"] if sys.platform=="darwin" else []
if sys.platform=="darwin":
    host+=["-isysroot",call(["xcrun","--show-sdk-path"]).stdout.decode().strip()]
machine=call([cc,*host,"-dM","-E","-x","c","-"],input=b"").stdout.decode().splitlines()
def macro(name):
    prefix="#define "+name+" "
    value,=[line[len(prefix):] for line in machine if line.startswith(prefix)]
    return int(value)
widths={n:int(macro(n)) for n in ("__SIZEOF_LONG__","__SIZEOF_LONG_LONG__","__SIZEOF_POINTER__")}
assert widths["__SIZEOF_LONG_LONG__"]==widths["__SIZEOF_POINTER__"]==8 and widths["__SIZEOF_LONG__"]==(4 if os.name=="nt" else 8)
rows={}
with TemporaryDirectory(prefix="neverd-fixed-oracle-") as td:
    d=Path(td)
    for name,test in cfg["sets"].items():
        units={}
        for role,h in test["units"].items():
            s=(p/"units"/(h+".c")).read_bytes()
            assert sha(s)==h
            units[role]=s.decode()
        file=repo/test["file"]
        code=file.read_text(encoding="utf-8").split(", "+name+") {",1)[1].split('R"C(',1)[1].split(')C"',1)[0]
        assert code==units["updated"]
        exe=d/"host.exe"
        hashes={}
        for role in ("original","updated"):
            (d/"kernel.c").write_text(units[role])
            call([cc,"-target","x86_64-linux-gnu",*test["flags"],"-O2","-fno-stack-protector","-fno-asynchronous-unwind-tables","-c","kernel.c","-o","kernel.o"],cwd=d)
            hashes[role]=sha((d/"kernel.o").read_bytes())
        assert hashes["original"]==hashes["updated"],(name,hashes)
        vals=list(dict.fromkeys(test["values"]+[ ((i*65519+173) % 131071)-65535 for i in range(257)]))
        entry=test["entry"]
        reference=units["updated"]
        for ident in test["names"]:
            reference=re.sub(r"\b"+ident+r"\b","ref_"+ident,reference)
        (d/"reference.c").write_text(reference)
        declarations="extern int ref_"+entry+"(int);\n"
        if "generated" in units:
            declarations=units["generated"]+"\n"+declarations
        checks="if (ref_"+entry+"(x) != want) return 1;"
        if "generated" in units:
            checks+="\nif ((int)"+entry+"(x) != want) return 2;"
        pairs=",".join("{"+str(i)+","+str(expected(name,i))+"}" for i in vals)
        main="\nint main(void) {\n const int rows[][2]={"+pairs+"};\n for (unsigned i=0;i<sizeof(rows)/sizeof(rows[0]);++i) {\nint x=rows[i][0], want=rows[i][1];\n"+checks+"\n}\nreturn 0;\n}\n"
        (d/"host.c").write_text(declarations+main)
        result={}
        for level in ("-O0","-O2"):
            call([cc,*host,"-std=gnu11",level,"-fno-strict-aliasing","-c","reference.c","-o","reference.o"],cwd=d)
            link=[cc,*host,"-std=gnu11",level,"-fno-strict-aliasing","host.c","reference.o","-o",exe]
            if os.name=="nt" and level=="-O0" and name=="AnUnsignedDivisionGuardZeroExtends":
                negative=sp.run(link,cwd=d,capture_output=True,timeout=60)
                assert negative.returncode!=0 and b"__udivti3" in negative.stdout+negative.stderr,negative
            call([*link,*(["--rtlib=compiler-rt"] if os.name=="nt" else [])],cwd=d)
            program=call([exe],cwd=d)
            assert not program.stdout and not program.stderr
            result[level]=program.returncode
        rows[name]=dict(objects=hashes,inputs=len(vals),generated="generated" in units,native=result,
                        values=sha(json.dumps([(v,expected(name,v)) for v in vals]).encode()))
out.mkdir(exist_ok=True,parents=True)
data=dict(head=head,source=sha((p/"inputs.json").read_bytes()),compiler=call([cc,"--version"]).stdout.decode().splitlines()[0],host=platform.platform(),
          widths=widths,rows=rows)
(out/"replay.json").write_text(json.dumps(data,indent=2)+"\n")
print("Checked all four Linux objects and native arithmetic at O0/O2",[(k,v["inputs"],v["generated"]) for k,v in rows.items()],flush=True)
