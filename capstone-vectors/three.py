from elftools.elf.elffile import ELFFile
from io import BytesIO
import hashlib
import json
import subprocess as sp

from public_clients import link

def snapshot(path):
    with path.open("rb") as f:
        elf=ELFFile(f)
        code={s.name:(s["sh_addr"], s.data()) for s in elf.iter_sections() if s["sh_flags"]&4}
        critical={s.name:(s["sh_addr"], s["sh_size"], hashlib.sha256(s.data()).hexdigest())
                  for s in elf.iter_sections() if s.name in (".rodata",".data.rel.ro",".got",".got.plt",".eh_frame_hdr",".eh_frame")}
        symbols={(s.name, s["st_value"], s["st_size"])
                 for s in elf.get_section_by_name(".symtab").iter_symbols()
                 if s["st_info"]["type"]=="STT_FUNC" and s["st_size"] and s["st_value"]}
        return dict(code=code, critical=critical, symbols=symbols)

def compare(old,new):
    owner="writeIntel32Vector"
    owner_section=".cs_x86_intel32_vector"
    def ownership(snap):
        current=[(i,s) for n,i,s in snap["symbols"] if n==owner]
        if not current:
            return []
        (start,size),=current
        text,body=snap["code"][owner_section]
        following=min((i for n,i,_ in snap["symbols"] if start<i<text+len(body)), default=text+len(body))
        return [start,size,following]
    left,right=ownership(old),ownership(new)
    sections={}
    for name in old["code"].keys()|new["code"].keys():
        if name not in old["code"] or name not in new["code"]:
            sections[name]=dict(present=[name in old["code"],name in new["code"]])
            continue
        before,a=old["code"][name]; after,b=new["code"][name]
        if before==after and a==b:
            continue
        outside=None
        if name==owner_section and left and right and left[0]==right[0] and left[2]==right[2]:
            pos=left[0]-before
            stop=left[2]-before
            outside=dict(before=a[:pos]==b[:pos], after=a[stop:]==b[stop:])
        sections[name]=dict(address_delta=after-before,size_delta=len(b)-len(a),outside=outside)
    critical={key:dict(address_delta=new["critical"][key][0]-value[0],
                       size_delta=new["critical"][key][1]-value[1],
                       image_equal=new["critical"][key][2]==value[2])
              for key, value in old["critical"].items()}
    tracked=("__wrap_X86_decodeRegisterFallback32", "writeVex32IndexedMemory", "writeIntel32Vex3Lane",
             "writeIntel32Vex2ShortMove", "writeIntel32LegacyMiss", "writeIntel32MMX",
             "writeIntel32ShiftImmediate", "writeIntel32WordShuffle", "X86_writeDisplacement")
    def sample(snap):
        return {n:[i,z,hashlib.sha256(b[i-a:i-a+z]).hexdigest()]
                for n,i,z in snap["symbols"] if n in tracked
                for a,b in snap["code"].values() if a<=i<i+z<=a+len(b)}
    before,after=sample(old),sample(new)
    targets={k:dict(base=before.get(k),entry=after.get(k),exact=before.get(k)==after.get(k))
             for k in before.keys()|after.keys()}
    return dict(owner=[left,right],changes=sections,critical=critical,targets=targets,
                functions_equal_outside_owner={s for s in old["symbols"] if s[0] not in (owner,"writeIntel32HexByte")}
                =={s for s in new["symbols"] if s[0] not in (owner,"writeIntel32HexByte")})

def group(root,work,base,build,lib,flags,save):
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    spec=json.loads((root/"source.json").read_bytes())
    for route in ("att","intel"):
        run("clang++","-O3","-DNDEBUG","-std=c++17","-I",base,"-I",base/"include",
            "-c",root/(route+"-driver.cpp"),"-o",work/(route+".o"))
    layouts={}
    ref={}
    for name,node in spec.items():
        run("git","-C",base,"read-tree","--reset","-u","HEAD")
        patch=root/(name+".patch")
        assert hashlib.sha256(patch.read_bytes()).hexdigest()==node["sha256"]
        if patch.stat().st_size:
            run("git","-C",base,"apply","--index",patch)
        assert get("git","-C",base,"write-tree")==node["tree"]
        run("cmake","--build",build,"--target","capstone_static","capstone_x86_printer_access","--parallel","4")
        helper,=build.rglob("libcapstone_x86_printer_access.a")
        wrappers=[helper,"-Wl,-T,"+str(base/"arch/X86/X86PrinterAccess.ld")]
        wrappers+=["-Wl,--wrap="+s for s in ("X86_get_op_access","X86_option","X86_postprinter",
                   "X86_scanNativeBatch","X86_decodeRegisterFallback32","X86_decodeATT32VectorMiss")]
        link(root,work,base,lib,[*flags,*wrappers],name,save)
        for route in ("att","intel"):
            run("clang++",work/(route+".o"),lib,*flags,*wrappers,"-o",work/(route+"-"+name))
        member=sp.check_output(["ar","p",lib,"X86Intel32VectorOutput.c.o"])
        elf=ELFFile(BytesIO(member))
        sections={s.name:dict(size=s["sh_size"],align=s["sh_addralign"],flags=s["sh_flags"])
                  for s in elf.iter_sections() if s.name.startswith((".text",".rodata",".cs_x86_intel32"))}
        symbols={s.name:[s["st_value"],s["st_size"]] for s in elf.get_section_by_name(".symtab").iter_symbols()
                 if s.name in ("writeIntel32HexByte","writeIntel32Vector")}
        images={route:snapshot(work/(route+"-"+name)) for route in ("api","att","intel")}
        if not ref:
            ref=images
        layouts[name]=dict(object=dict(sections=sections,symbols=symbols),routes={
                          route:compare(ref[route],image) for route,image in images.items()})
    save("observed",dict(source=spec,layouts=layouts))
    save("complete",dict(complete=True,source=spec))
