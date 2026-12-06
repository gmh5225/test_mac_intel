from pathlib import Path
import re
import subprocess as sp

def profile(work,variants,fixtures,save):
    counters={}
    for tag in variants:
        exe=work/("api-"+tag)
        counters[tag]={}
        film={}
        selected=("cs_disasm_iter","cs_decode_full_insn","PPC_getInstruction",
                  "Mips_getInstruction","cs_disasm_iter_skipdata")
        for symbol in selected[:2]:
            body=sp.check_output(["objdump","-d","--disassemble="+symbol,exe],text=True)
            film[symbol]=body[-90000:]
        save("decoder-"+tag,film)
        for sample in ("ppc64el-ls","mips64el-ls"):
            f,arch,address,_=fixtures[sample]
            records=work/("callgrind-"+tag+"-"+sample)
            proc=sp.run(["valgrind","--tool=callgrind","--branch-sim=yes","--dump-instr=yes",
                         "--collect-jumps=yes","--callgrind-out-file="+str(records),
                         exe,arch,f,"0","3",str(address)],capture_output=True,text=True,timeout=120)
            if proc.returncode!=0:
                print(proc.stderr[-5000:],flush=True)
                proc.check_returncode()
            values=list(map(int,proc.stdout.split()))
            assert len(values)==6 and min(values[:3])>0
            annotated=sp.check_output(["callgrind_annotate","--threshold=100","--auto=no","--show=Ir,Bc,Bcm,Bi,Bim",records],
                                       text=True,timeout=60)
            rows={}
            for key in ("PROGRAM TOTALS",*selected):
                hits=[line.strip() for line in annotated.splitlines()
                      if re.search(r"(?<![\w])"+re.escape(key)+r"(?![\w])",line)]
                rows[key]=hits
            assert all(rows[k] for k in ("PROGRAM TOTALS","cs_disasm_iter","cs_decode_full_insn",
                                          "PPC_getInstruction" if arch=="ppc64el" else "Mips_getInstruction"))
            field=records.read_text().splitlines()
            funcs={}
            active=""
            trace=[]
            for line in field:
                if line.startswith("fn="):
                    raw=line[3:]
                    item=re.match(r"^\((\d+)\)(?: (.*))?$",raw)
                    if item:
                        number,name=item.groups()
                        if name:
                            funcs[number]=name
                        active=funcs.get(number,"")
                    else:
                        active=raw
                    if active in selected:
                        trace.append(line)
                    continue
                if active in selected and (line.startswith(("0x","+","-","*","jump=","jcnd=","calls=","cfn="))):
                    trace.append(line)
            counters[tag][sample]=dict(checks=values[2:],summary=rows,counters=[line for line in field if line.startswith(("positions:","events:","summary:"))],
                                            trace=trace)
            records.unlink()
            save("decoder-counters",counters)
    for sample in ("ppc64el-ls","mips64el-ls"):
        assert len({tuple(v[sample]["checks"]) for v in counters.values()})==1

