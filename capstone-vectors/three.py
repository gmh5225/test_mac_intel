import json
import subprocess as sp

def group(root,work,source,build,lib,ice,flags,save,config,cases):
    run=lambda *a:sp.run(a,check=True)
    get=lambda *a:sp.check_output(a,text=True).strip()
    run("cmake","--build",build,"--target","capstone_x86_printer_access","--parallel","4")
    helper,=build.rglob("libcapstone_x86_printer_access.a")
    common=["clang","-std=c11","-O2","-Wall","-Wextra","-Werror","-I",source,"-I",source/"include",
            root/"routes.c",lib,*flags,helper,"-Wl,-T,"+str(source/"arch/X86/X86PrinterAccess.ld")]
    wrapped=["X86_get_op_access","X86_option","X86_postprinter","X86_scanNativeBatch",
             "X86_decodeRegisterFallback32","X86_decodeATT32VectorMiss"]
    targets=["X86_writeMemoryOutput","X86_writeVectorOutput","X86_writeEvexMemoryDispatch",
             "X86_writeEvexFmaMemory64","X86_writeVexOutputMiss","X86_decodeOutputMiss64","X86_getInstruction"]
    common+=["-Wl,--wrap="+n for n in wrapped]
    ordinary=work/"ordinary"
    tracer=work/"trace"
    run(*common,"-o",ordinary)
    run(*common,"-DTRACK_WRITERS",*("-Wl,--wrap="+n for n in targets),"-o",tracer)
    names=["scalar_memory","shared_vector","evex_memory","evex_fma","vex_miss","fast_miss","canonical"]
    families=["legacy","0f","mandatory_prefix","vex2","vex3","evex","invalid"]
    report={}
    for name in ("libmvec-amd64","putty-complete","openssl-expanded"):
        _,data,index,bits=cases[name+"/1"]
        assert bits=="64"
        ref=get(ordinary,data,index)
        found,*rows=get(tracer,data,index).splitlines()
        assert found==ref and len(rows)>len(names),(name,ref,found)
        metrics={}
        for expected, line in enumerate(rows[:len(names)]):
            i,t,h,*values=map(int,line.split())
            assert i==expected and len(values)==14 and t>=h
            by_shape={kind:[values[2*k],values[2*k+1]] for k,kind in enumerate(families)}
            assert all(a>=b for a,b in by_shape.values())
            metrics[names[i]]=dict(attempted=t,accepted=h,per_family=by_shape)
        forms=[]
        for row in rows[len(names):]:
            label,key,count,accepted,leaf,canonical=row.split()
            assert label=="key"
            key,count,accepted,leaf,canonical=map(int,(key,count,accepted,leaf,canonical))
            assert count >= max(accepted,leaf,canonical)
            forms.append(dict(family=families[key>>21],map=(key>>16)&31,opcode=(key>>8)&255,
                              pp=(key>>6)&3,w=(key>>5)&1,width=(key>>3)&3,address=(key>>1)&3,
                              mod_nonzero=bool(key&1),count=count,accepted=accepted,
                              missed=count-accepted,later_leaf=leaf,canonical=canonical))
        accounted=sum(x["count"] for x in forms)
        vector=metrics["shared_vector"]["per_family"]
        assert accounted==sum(vector[f][0] for f in families[3:6]),(accounted,vector)
        report[name]=dict(match=ref,metrics=metrics,forms=sorted(forms,key=lambda f:f["missed"],reverse=True))
    save("observed",dict(source=json.loads((root/"source.json").read_bytes()),report=report))
    save("complete",dict(complete=True,source=json.loads((root/"source.json").read_bytes())))
