from pathlib import Path
from tempfile import TemporaryDirectory
from elftools.elf.elffile import ELFFile
import hashlib
import json
import os
import platform
from forms import forms, begin, end
import subprocess as sp

p = Path(__file__).resolve().parent
src, out = p.parent/"source", p.parent/"evidence"
out.mkdir(exist_ok=True)
meta = json.loads((p/"source.json").read_bytes())
run = lambda *args: sp.run(args, check=True)
get = lambda *args: sp.check_output(args, text=True).strip()
assert get("git", "-C", src, "rev-parse", "HEAD") == meta["checkout"]

def save(name, data):
    (out/(name+".json")).write_text(json.dumps(data, indent=2)+"\n")

def layout(path, names):
    with path.open("rb") as stream:
        elf = ELFFile(stream)
        sections = {s.name:[s["sh_addr"],s["sh_size"],hashlib.sha256(s.data()).hexdigest()]
                    for s in elf.iter_sections() if s.name in (".text", ".rodata", ".data.rel.ro",".eh_frame",".eh_frame_hdr",".bss",".cs_x86_att_records",
                       ".cs_x86_operand_access_text", ".cs_riscv_alias_match", ".cs_mips_alias_match",
                       ".cs_x86_att32_indexed", ".cs_x86_att_legacy32", ".cs_x86_att_plain32",
                       ".cs_x86_att_vex3_lanes", ".cs_x86_intel32_vector", ".cs_x86_legacy32_memory",
                       ".cs_x86_amd64_text", ".cs_alias_lookup", ".cs_x86_i386_text", ".cs_x86_att_miss",
                       ".cs_x86_amd64_rodata",".cs_x86_amd64_pair_text",".cs_aarch64_register_append", ".cs_x86_scalar64_miss", ".cs_x86_vector_fallback64_text", ".cs_x86_vex_packed_single",".cs_x86_att32_vzero",".cs_x86_att32_mmx", ".cs_riscv_detail_groups")}
        table = elf.get_section_by_name(".symtab")
        symbols = {name: sorted({(s["st_value"], s["st_size"]) for s in table.get_symbol_by_name(name) or ()})
                   for name in names}
        loads = [(seg["p_vaddr"], seg["p_filesz"], seg["p_memsz"], seg["p_flags"])
                 for seg in elf.iter_segments() if seg["p_type"] == "PT_LOAD"]
    return dict(sections=sections, symbols=symbols, loads=loads)

with TemporaryDirectory(dir=os.environ["RUNNER_TEMP"]) as temp:
    w = Path(temp)
    b = w/"build"
    (w/"third_party").mkdir()
    (w/"third_party/capstone").symlink_to(src)
    (w/"cmake").mkdir()
    (w/"cmake/NeverDCapstoneCompilerOptions.inc").write_bytes(
        (p/"NeverDCapstoneCompilerOptions.inc").read_bytes())
    (w/"CMakeLists.txt").write_text(f"""cmake_minimum_required(VERSION 3.22)
project(layout C CXX)
{(p/'NeverDCapstoneFragment.txt').read_text()}
add_executable(mapping_probe "{p/'probe.c'}")
target_link_libraries(mapping_probe PRIVATE capstone_static m)
target_link_options(mapping_probe PRIVATE -no-pie)
add_executable(mapping_api "{p/'probe.c'}")
target_compile_definitions(mapping_api PRIVATE PUBLIC_ITERATOR)
target_link_libraries(mapping_api PRIVATE capstone_static m)
target_link_options(mapping_api PRIVATE -no-pie)
""")
    result = {}
    mapping=src/'arch/RISCV/RISCVMapping.c'
    original=mapping.read_text()
    before=original.index('\tget_detail(MI)->groups_count = 0;',original.index('void RISCV_add_groups('))
    after=original.index('\n\tRISCV_add_adhoc_groups(MI);',before)
    for label, form in {'base':None,**forms}.items():
        if form is not None:
            text = original[:before]+form[0]+original[after:]
            start = text.index(begin)
            stop = text.index(end, start)
            text = text[:start]+form[2]+text[stop:]
            for a, b0 in form[1]:
                assert text.count(a)==1
                text = text.replace(a,b0)
            mapping.write_text(text)
        flags = ["-G","Ninja","-DCMAKE_BUILD_TYPE=Release","-DCMAKE_C_COMPILER=clang",
                 "-DCMAKE_CXX_COMPILER=clang++","-DCAPSTONE_BUILD_STATIC_LIBS=ON",
                 "-DCAPSTONE_BUILD_SHARED_LIBS=OFF","-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF",
                 "-DCAPSTONE_BUILD_CSTOOL=OFF","-DCAPSTONE_BUILD_LEGACY_TESTS=OFF","-DCAPSTONE_BUILD_CSTEST=OFF"]
        flags += [f"-DCAPSTONE_{a}_SUPPORT=ON" for a in ("ARM","AARCH64","MIPS","PPC","X86","RISCV")]
        run("cmake","-S",w,"-B",b,*flags)
        run("cmake","--build",b,"--parallel","4","--target","mapping_probe","mapping_api")
        exe=b/"mapping_probe"
        api=b/"mapping_api"
        run(exe)
        run(api)
        obj,=b.rglob("RISCVMapping.c.o")
        want = ("X86_get_insn_id","X86_mapping_extent","RISCV_add_groups","RISCV_add_mapped_groups","RISCV_LLVM_printInstruction","printRegNameAlt","cs_disasm_iter","X86_disasmIterText",
                "X86_decodeRegisterFallback32","__wrap_X86_decodeRegisterFallback32",
                "writeIntel32Vector","writeVex32IndexedMemory","writeIntel32Vex3Lane",
                "X86_writeATT32LegacyMemory","writeATT32Vex3Lane","writeVex32Memory","AArch64_getInstruction","ARM_getInstruction",
                "PPC_getInstruction","Mips_getInstruction","RISCV_getInstruction",
                "decodeATTExtra32","writeATT32Vex3Lane","x86_i386_modrm_plans",
                "X86_writeATT32Legacy","X86_decodeATT32LegacyMemoryMiss","decodeIntel32LegacyMemoryMiss",
                "X86_decodeATT32Record","decodeATT32IndexedRecord","__wrap_X86_decodeATT32VectorMiss",
                "X86_decodeIntel64ScalarMiss","X86_decodeATT64ScalarMiss","X86_decodeOutputMiss64",
                "X86_disasmIterATT64","X86_scanNativeBatch","writeATT64OutputMiss","tryOutput64","amd64_register_pair_text","AArch64_appendRegisterName","X86_decodeATT32Record","__wrap_X86_get_op_access")
        result[label]=dict(program=layout(exe,want), api=layout(api,want), object=layout(obj,want))
    mapping.write_text(original)
    save("layout",result)
    removed=sum(f.stat().st_size for f in w.rglob("*") if f.is_file() and not f.is_symlink())
assert not w.exists()
save("cleanup",dict(removed=True,bytes=removed))
save("complete",dict(complete=True,source=meta,isa=platform.machine()))
