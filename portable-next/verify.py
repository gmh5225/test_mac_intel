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
result = {}
text = {}
text_relocations = {}
global_offset_tables = {}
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
            run("cmake", "--build", build, "--parallel", "4", "--target", "link_probe", "x86_simple_output", "aarch64_postprocess")
            run("ctest", "--test-dir", build, "--no-tests=error", "--output-on-failure", "-R", "^unit_(x86_simple_output|aarch64_postprocess)$")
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
            payload = exe.read_bytes()
            for line in get("objdump","-h",exe).splitlines():
                columns=line.split()
                if len(columns)<7 or columns[1] not in (".text",".rodata",".data.rel.ro"):
                    continue
                name=columns[1]
                size, address, offset = (int(columns[i],16) for i in (2,3,5))
                data = payload[offset:offset+size]
                assert len(data) == size
                sections[name] = dict(address=address,size=size,sha256=sha(data))
                if isa == "x86_64" and name == ".text":
                    text[stage] = data
            if isa == "x86_64":
                relocations = {}
                within_text = False
                for line in get("readelf","-Wr",exe).splitlines():
                    if line.startswith("Relocation section "):
                        within_text = line.startswith("Relocation section '.rela.text' ")
                    elif within_text:
                        cells = line.split()
                        if len(cells)>=7 and cells[2].startswith("R_X86_64_"):
                            location = int(cells[0],16)
                            relocations[location] = dict(type=cells[2],target=int(cells[3],16),
                                                         name=cells[4],addend=" ".join(cells[5:]))
                assert relocations
                text_relocations[stage] = relocations
            if isa == 'x86_64':
                slots = {}
                for line in get('objdump', '-h', exe).splitlines():
                    cells = line.split()
                    if len(cells) < 7 or cells[1] not in ('.got', '.got.plt'):
                        continue
                    size, address, offset = (int(cells[i],16) for i in (2,3,5))
                    assert size % 8 == 0 and address % 8 == 0
                    for i in range(0,size,8):
                        slots[address+i] = ('value',int.from_bytes(payload[offset+i:offset+i+8],'little'))
                dynamic = False
                for line in get('readelf', '-Wr', exe).splitlines():
                    if line.startswith('Relocation section '):
                        dynamic = line.split()[2] in ("'.rela.dyn'", "'.rela.plt'")
                        continue
                    cells = line.split()
                    if not dynamic or len(cells) < 4 or not cells[2].startswith('R_X86_64_'):
                        continue
                    location = int(cells[0],16)
                    if location not in slots:
                        continue
                    if cells[2] in ('R_X86_64_GLOB_DAT','R_X86_64_JUMP_SLOT') and len(cells) >= 7:
                        assert cells[-2:] == ['+', '0'],cells
                        slots[location] = ('symbol',cells[4])
                    elif cells[2] == 'R_X86_64_RELATIVE':
                        slots[location] = ('value',int(cells[3],16))
                    else:
                        slots[location] = ('unclassified',cells[2])
                assert slots
                global_offset_tables[stage] = slots
            objects={name:sha(sp.check_output(["ar","p",str(library),name])) for name in get("ar","t",library).splitlines()}
            result[stage] = dict(executable=sha(exe.read_bytes()), archive=sha(library.read_bytes()),
                                 access=sha(access.read_bytes()), output=rec, loads=loads,sections=sections,objects=objects)
        assert len({z["output"] for z in result.values()})==1
        if isa=="aarch64":
            assert all(v==result["base"] for v in result.values())
        else:
            before,after = (result[tag]["sections"] for tag in ("isolated","record"))
            assert all(before[n]==after[n] for n in (".rodata",".data.rel.ro"))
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
                if other is None or any(reloc[k] != other[k] for k in ('type','name','addend')):
                    continue
                offset = location-address
                a = int.from_bytes(left[offset:offset+4],'little',signed=True)
                b = int.from_bytes(right[offset:offset+4],'little',signed=True)
                if reloc['type'] in ('R_X86_64_GOTPCREL','R_X86_64_GOTPCRELX','R_X86_64_REX_GOTPCRELX'):
                    if reloc['addend'] != '- 4':
                        continue
                    got_a,got_b = location+4+a, location+4+b
                    slot_a = global_offset_tables['isolated'].get(got_a)
                    slot_b = global_offset_tables['record'].get(got_b)
                    expected_a = ('value',reloc['target']) if reloc['target'] else ('symbol',reloc['name'])
                    expected_b = ('value',other['target']) if other['target'] else ('symbol',other['name'])
                    if slot_a != expected_a or slot_b != expected_b:
                        observed[-1].update(slots=[slot_a,slot_b],expected=[expected_a,expected_b],
                                            addresses=[hex(got_a),hex(got_b)])
                        continue
                    trace = dict(slots=[hex(got_a),hex(got_b)], resolved=[slot_a,slot_b])
                elif reloc['type'] in ('R_X86_64_PC32','R_X86_64_PLT32'):
                    assert b-a == other['target']-reloc['target']
                    trace = {}
                else:
                    continue
                covered |= word & delta_bytes
                qualified_relocations.append(dict(address=hex(location),name=reloc['name'],
                    target_before=hex(reloc['target']),target_after=hex(other['target']),
                    bytes=len(word & delta_bytes),**trace))
            diagnostic=dict(complete=covered==delta_bytes,ordinary_bytes=len(delta_bytes),
                            approved=qualified_relocations,observed=observed,
                            unexpected=[hex(a) for a in sorted(delta_bytes-covered)[:50]])
            save('relocation-proof',diagnostic)
            assert diagnostic['complete'],diagnostic
            previous=result["isolated"]["objects"]
            changed=result["record"]["objects"]
            assert previous.keys()==changed.keys()
            assert previous == changed


        save("complete", dict(complete=True, isa=isa, source=meta, result=result, tests=1))
    finally:
        bytes_to_remove = sum(f.stat().st_size for f in w.rglob("*") if f.is_file())
assert not w.exists()
save("cleanup", dict(removed=True, bytes=bytes_to_remove))

