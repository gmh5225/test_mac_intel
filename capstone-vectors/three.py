from collections import Counter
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
        all_rows=get(tracer,data,index).splitlines()
        found,*rows = [row for row in all_rows if not row.startswith("F\t")]
        menu=Counter()
        instances={}
        for each in all_rows:
            if each.startswith("F\t"):
                _,fam,mnemonic,ops,example=each.split("\t")
                form=tuple((families[int(fam)],mnemonic,ops))
                menu[form]+=1
                instances.setdefault(form,example)
        assert found==ref and len(rows)==len(names),(name,ref,found)
        metrics={}
        for expected, line in enumerate(rows):
            i,t,h,*values=map(int,line.split())
            assert i==expected and len(values)==14 and t>=h
            by_shape={kind:[values[2*k],values[2*k+1]] for k,kind in enumerate(families)}
            assert all(a>=b for a,b in by_shape.values())
            metrics[names[i]]=dict(attempted=t,accepted=h,per_family=by_shape)
        assert sum(menu.values())==metrics["canonical"]["accepted"]
        forms=[dict(family=fam,mnemonic=m,operands=ops,count=count,example=instances[(fam,m,ops)])
               for (fam,m,ops),count in menu.most_common(40)]
        report[name]=dict(match=ref,metrics=metrics,canonical_forms=forms)
    save("observed",dict(source=json.loads((root/"source.json").read_bytes()),report=report))
    save("complete",dict(complete=True,source=json.loads((root/"source.json").read_bytes())))
