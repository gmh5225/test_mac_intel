from pathlib import Path
import hashlib
import json
import os
import platform
import subprocess as sp
import tempfile

p = Path(__file__).resolve().parent
root = p.parent
src = root / "source"
evidence = root / "evidence"
evidence.mkdir(exist_ok=True)
meta = json.loads((p / "source.json").read_bytes())
isa = platform.machine()
assert isa in ("aarch64", "x86_64")
active = "arm" if isa == "aarch64" else "x86"
sha = lambda b: hashlib.sha256(b).hexdigest()
get = lambda *cmd: sp.check_output(cmd, text=True).strip()
def run(*args):
    sp.run(args, check=True)
def save(name, value):
    (evidence / (name + ".json")).write_text(json.dumps(value, indent=2) + "\n")
assert get("git", "-C", src, "rev-parse", "HEAD") == meta["base"]["commit"]
def bytes_at(ranges, address, length):
    for start, data in ranges:
        offset = address - start
        if 0 <= offset and offset + length <= len(data):
            return data[offset : offset + length]
    return None


def compare_lea(before, after, data_before, data_after):
    old_address, old_bytes, old_rel = before
    new_address, new_bytes, new_rel = after
    old_ranges, (old_registers, old_size) = data_before
    new_ranges, (new_registers, new_size) = data_after
    assert old_size == new_size and old_size > 0
    assert bytes_at(old_ranges, old_registers, old_size) is not None
    assert bytes_at(old_ranges, old_registers, old_size) == bytes_at(new_ranges, new_registers, new_size)
    assert len(old_bytes) == len(new_bytes) > 0 and old_address == new_address
    assert old_rel.keys() == new_rel.keys() and old_rel
    changed = {i for i, (a, b) in enumerate(zip(old_bytes, new_bytes)) if a != b}
    covered = set()
    report = []
    hex_digits = b"0123456789abcdef\0"
    for offset, (kind, old_value, name, old_addend) in old_rel.items():
        affected = set(range(offset, offset + 4)) & changed
        if not affected:
            continue
        new_kind, new_value, new_name, new_addend = new_rel[offset]
        old_word = int.from_bytes(old_bytes[offset : offset + 4], "little", signed=True)
        new_word = int.from_bytes(new_bytes[offset : offset + 4], "little", signed=True)
        old_target = old_word + old_address + offset + 4
        new_target = new_word + new_address + offset + 4
        assert old_target == old_value + old_addend + 4 and new_target == new_value + new_addend + 4
        r0 = old_target - old_registers
        r1 = new_target - new_registers
        explanation = None
        if kind == new_kind and kind in ("R_X86_64_PC32", "R_X86_64_PLT32"):
            if name == new_name and old_addend == new_addend:
                explanation = "symbol"
            elif 0 <= r0 == r1 < old_size:
                explanation = "register table"
            elif bytes_at(old_ranges, old_target, len(hex_digits)) == hex_digits == \
                    bytes_at(new_ranges, new_target, len(hex_digits)):
                explanation = "hexadecimal digits"
        if explanation:
            covered.update(affected)
        report.append(dict(offset=offset, old_name=name, new_name=new_name, targets=[old_target,new_target],
                           register_offsets=[r0,r1], explanation=explanation))
    evidence = dict(complete=covered == changed, addresses=[old_address, new_address],
                    changed=len(changed), explanations=report, unexplained=sorted(changed - covered))
    save("lea-effective-targets", evidence)
    assert evidence["complete"], evidence


result = {}
text = {}
arm_rows = {}
text_relocations = {}
lea = {}
lea_data = {}
with tempfile.TemporaryDirectory(dir=os.environ["RUNNER_TEMP"]) as work:
    w = Path(work)
    build = w / "build"
    (w / "CMakeLists.txt").write_text(
        "cmake_minimum_required(VERSION 3.22)\nproject(layout_probe C CXX)\n"
        "enable_testing()\n"
        'add_subdirectory("' + str(src) + '" capstone)\n'
        "add_executable(link_probe probe.c)\n"
        "target_link_libraries(link_probe PRIVATE capstone_static m)\n"
        "target_link_options(link_probe PRIVATE LINKER:--emit-relocs)\n"
        'target_include_directories(link_probe PRIVATE "' + str(src) + '")\n' 
    )
    (w / "probe.c").write_bytes((p / "probe.c").read_bytes())
    try:
        for stage in ("base","isolated","record"):
            node = meta[stage]
            run("git", "-C", src, "read-tree", "--reset", "-u", "HEAD")
            patch = p / (stage + ".patch")
            assert sha(patch.read_bytes()) == node["sha256"]
            if patch.stat().st_size:
                run("git", "-C", src, "apply", "--index", patch)
            assert get("git", "-C", src, "write-tree") == node["tree"]
            flags = ["-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_C_COMPILER=clang", "-DCMAKE_CXX_COMPILER=clang++",
                     "-DCAPSTONE_BUILD_STATIC_LIBS=ON", "-DCAPSTONE_BUILD_SHARED_LIBS=OFF",
                     "-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF", "-DCAPSTONE_BUILD_CSTOOL=OFF",
                     "-DCAPSTONE_BUILD_LEGACY_TESTS=OFF", "-DCAPSTONE_BUILD_CSTEST=ON"]
            flags += [f"-DCAPSTONE_{arch}_SUPPORT=ON" for arch in ("ARM", "AARCH64", "MIPS", "PPC", "X86", "RISCV")]
            run("cmake", "-S", w, "-B", build, "-G", "Ninja", *flags)
            run("cmake", "--build", build, "--parallel", "4", "--target", "link_probe", "x86_simple_output")
            run("ctest", "--test-dir", build, "--no-tests=error", "--output-on-failure", "-R", "^unit_x86_simple_output$")
            exe = build / "link_probe"
            symbols = get("nm", "--defined-only", exe)
            assert " X86_decodeATT32Record" in symbols and " __wrap_X86_option" in symbols
            assert (" decodeATTExtra32" in symbols) == (active == "x86")
            assert (" __wrap_X86_scanNativeBatch" in symbols) == (active == "x86")
            assert (" X86_disasmIterATT64" in symbols) == (active == "x86")
            loads = ["".join(line.split()[6:-1]) for line in get("readelf", "-lW", exe).splitlines()
                     if line.strip().startswith("LOAD ")]
            assert loads and not any("W" in f and "E" in f for f in loads)
            library, = build.rglob("libcapstone.a")
            access, = build.rglob("libcapstone_x86_printer_access.a")
            rec = get(exe)
            sections={}
            ranges = []
            payload = exe.read_bytes()
            for line in get("objdump","-h",exe).splitlines():
                columns=line.split()
                if isa == "x86_64" and len(columns) >= 7 and columns[1] in (
                        ".rodata", ".cs_x86_operand_access_rodata", ".cs_x86_att_legacy32",
                        ".cs_x86_att_vex2_codecs", ".cs_x86_att32_indexed"):
                    size, address, offset = (int(columns[i],16) for i in (2,3,5))
                    ranges.append((address,payload[offset:offset+size]))
                if len(columns)<7 or columns[1] not in (".text",".rodata",".data.rel.ro",".cs_arm_detail_init",".cs_x86_att_records",".cs_x86_att32_lea"):
                    continue
                name=columns[1]
                size, address, offset = (int(columns[i],16) for i in (2,3,5))
                data = payload[offset:offset+size]
                assert len(data) == size
                sections[name] = dict(address=address,size=size,sha256=sha(data))
                if isa == "x86_64" and name == ".text":
                    text[stage] = data
                if isa == 'aarch64' and name == '.cs_x86_att_records':
                    arm_rows[stage] = data
                if isa == "x86_64" and name == ".cs_x86_att32_lea":
                    lea[stage] = [address, data, {}]
            if isa == "x86_64":
                relocations = {}
                within_text = False
                within_lea = False
                for line in get("readelf","-Wr",exe).splitlines():
                    if line.startswith("Relocation section "):
                        within_text = line.startswith("Relocation section '.rela.text' ")
                        within_lea = line.startswith("Relocation section '.rela.cs_x86_att32_lea' ")
                    elif within_lea:
                        cells = line.split()
                        if len(cells) >= 7 and cells[2].startswith("R_X86_64_") and stage in lea:
                            location = int(cells[0],16) - lea[stage][0]
                            lea[stage][2][location] = (cells[2], int(cells[3],16), cells[4],
                                                       int(cells[6],16) * (-1 if cells[5]=='-' else 1))
                    elif within_text:
                        cells = line.split()
                        if len(cells)>=7 and cells[2].startswith("R_X86_64_"):
                            location = int(cells[0],16)
                            relocations[location] = dict(type=cells[2],target=int(cells[3],16),
                                                         name=cells[4],addend=" ".join(cells[5:]))
                assert relocations
                text_relocations[stage] = relocations
                regs = [(int(c[0],16),int(c[1],16)) for c in
                        (line.split() for line in get("nm","-S","--defined-only",exe).splitlines())
                        if len(c)==4 and c[-1]=="att_registers"]
                if stage in lea:
                    assert len(regs)==1,regs
                    lea_data[stage]=(ranges,regs[0])
            objects={name:sha(sp.check_output(["ar","p",str(library),name])) for name in get("ar","t",library).splitlines()}
            result[stage] = dict(executable=sha(exe.read_bytes()), archive=sha(library.read_bytes()),
                                 access=sha(access.read_bytes()), output=rec, loads=loads,sections=sections,objects=objects)
        assert len({z["output"] for z in result.values()})==1
        if isa=="aarch64":
            lhs,rhs=(result[k] for k in ('isolated','record'))
            assert lhs['archive']==rhs['archive'] and lhs['objects']==rhs['objects']
            for section in ('.text','.rodata','.data.rel.ro','.cs_arm_detail_init'):
                assert lhs['sections'].get(section)==rhs['sections'].get(section),section
            before,after=(arm_rows[tag] for tag in ('isolated','record'))
            assert len(before)==len(after)>0
            delta=[(i,a,b) for i,(a,b) in enumerate(zip(before,after)) if a!=b]
            save('arm-host-record-data-delta',dict(complete=True,bytes=delta))
            assert len(delta)==2 and all(a==0xc6 and b==0xc7 for _,a,b in delta),delta
        else:
            before,after = (result[tag]["sections"] for tag in ("isolated","record"))
            assert all(before[n]==after[n] for n in (".rodata",".data.rel.ro",".cs_arm_detail_init"))
            address = before[".text"]["address"]
            assert address == after[".text"]["address"] and before[".text"]["size"] == after[".text"]["size"]
            left, right = (text[tag] for tag in ("isolated","record"))
            before_reloc,after_reloc = (text_relocations[tag] for tag in ("isolated","record"))
            delta_bytes = {address+i for i,(a,b) in enumerate(zip(left,right)) if a!=b}
            covered = set()
            qualified_relocations = []
            observed = []
            for location,reloc in before_reloc.items():
                word = set(range(location,location+4))
                if not word & delta_bytes:
                    continue
                other = after_reloc.get(location)
                observed.append(dict(address=hex(location),before=reloc,after=other))
                if (other is None or False or
                    reloc['type'] not in ('R_X86_64_PC32','R_X86_64_PLT32') or
                    any(reloc[k]!=other[k] for k in ('type','name','addend'))):
                    continue
                offset=location-address
                a=int.from_bytes(left[offset:offset+4],'little',signed=True)
                b=int.from_bytes(right[offset:offset+4],'little',signed=True)
                assert b-a == other['target']-reloc['target']
                covered |= word & delta_bytes
                qualified_relocations.append(dict(address=hex(location),name=reloc['name'],
                                                  target_before=hex(reloc['target']),
                                                  target_after=hex(other['target']),bytes=len(word & delta_bytes)))
            diagnostic=dict(complete=covered==delta_bytes,ordinary_bytes=len(delta_bytes),
                            approved=qualified_relocations,observed=observed,
                            unexpected=[hex(a) for a in sorted(delta_bytes-covered)[:50]])
            save('relocation-proof',diagnostic)
            assert diagnostic['complete'] and not delta_bytes,diagnostic
            compare_lea(lea["isolated"], lea["record"],lea_data["isolated"],lea_data["record"])
            previous=result["isolated"]["objects"]
            changed=result["record"]["objects"]
            assert previous.keys()==changed.keys()
            assert {k for k in previous if previous[k]!=changed[k]}=={"X86Vex32Output.c.o"}


        save("complete", dict(complete=True, isa=isa, source=meta, result=result, tests=1))
    finally:
        bytes_to_remove = sum(f.stat().st_size for f in w.rglob("*") if f.is_file())
assert not w.exists()
save("cleanup", dict(removed=True, bytes=bytes_to_remove))

