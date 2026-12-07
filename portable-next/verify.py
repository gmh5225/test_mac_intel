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
placements = {}
qualified = {}
slots = {}
def relocation_map(executable, sections):
    relevant = set(sections).intersection(('.text', '.rodata', '.cs_arm_detail_init', '.cs_aarch64_detail_init', '.data.rel.ro'))
    mappings = {name: {} for name in relevant}
    active = None
    for line in get('readelf', '-Wr', executable).splitlines():
        if line.startswith('Relocation section '):
            prefix = line.split("'")[1]
            active = prefix.removeprefix('.rela') if prefix.startswith('.rela') else None
            continue
        if active not in mappings:
            continue
        cells = line.split()
        if len(cells) < 7 or not cells[2].startswith('R_X86_64_'):
            continue
        location = int(cells[0], 16) - sections[active]['address']
        mappings[active][location] = (cells[2], int(cells[3], 16), cells[4],
                                      (1 if cells[5] == '+' else -1) * int(cells[6], 16))
    return mappings


def effective_changes(name, before, after, counts, slots):
    offsets = set()
    expected = {'R_X86_64_64': (8, False), 'R_X86_64_PC32': (4, True),
                'R_X86_64_PLT32': (4, True), 'R_X86_64_GOTPCRELX': (4, True),
                'R_X86_64_GOTPCREL': (4, True),
                'R_X86_64_REX_GOTPCRELX': (4, True), 'R_X86_64_32': (4, False),
                'R_X86_64_32S': (4, False)}
    old_address, a, old_relocs = before
    new_address, b, new_relocs = after
    assert len(a)==len(b)
    changed = {i for i,(x,y) in enumerate(zip(a,b)) if x!=y}
    matching, observed = [], []
    for offset, old in old_relocs.items():
        kind, target, symbol, addend = old
        width, relative = expected.get(kind, (4, False))
        touched = set(range(offset, offset + width)) & changed
        if not touched:
            continue
        new = new_relocs.get(offset)
        av = int.from_bytes(a[offset:offset+width], 'little', signed=relative)
        bv = int.from_bytes(b[offset:offset+width], 'little', signed=relative)
        p_change = (new_address-old_address) if relative else 0
        same_symbol = new and (new[0],new[2]) == (kind,symbol)
        same_addend = new and new[3]==addend
        same_relocation_effect = same_symbol and bv-av == new[1]+new[3]-target-addend-p_change
        data_section = counts.get(symbol)
        same_section_target = (same_relocation_effect and data_section and
                               0<=addend+(4 if relative else 0)<data_section[0] and
                               0<=new[3]+(4 if relative else 0)<data_section[1])
        resolved = kind in expected and same_relocation_effect and (same_addend or same_section_target)
        if not resolved and 'GOTPCREL' in kind and same_symbol and same_addend:
            addresses=(old_address+offset+av-addend,new_address+offset+bv-addend)
            got=[got_ref(slots[tag], a, node) for tag,a,node in
                 zip(('isolated','record'),addresses,(old,new))]
            resolved = got[0] is not None and got[0] == got[1]
        else:
            got = []
        detail = dict(got=got, offset=hex(offset), bytes=len(touched), before=old, after=new,
                      value=[av,bv], same_effect=bool(resolved))
        observed.append(detail)
        if resolved:
            offsets |= touched
            matching.append(detail)
    return dict(section=name,complete=changed==offsets,changed=len(changed),compared=len(a),
                covered=len(offsets),observed=len(observed),
                unresolved=[x for x in observed if not x['same_effect']][:60],
                unexpected=[hex(i) for i in sorted(changed-offsets)[:70]],
                examples=matching[:18])


def got_entries(exe):
    segments = []
    payload = exe.read_bytes()
    for line in get('objdump','-h',exe).splitlines():
        words=line.split()
        if len(words)<7 or words[1] not in ('.got','.got.plt'):
            continue
        size, address, offset = (int(words[i],16) for i in (2,3,5))
        segments.append((address, payload[offset:offset+size]))
    relocations = {}
    current = False
    for line in get('readelf','-Wr',exe).splitlines():
        if line.startswith('Relocation section '):
            current = line.split("'")[1] in ('.rela.dyn','.rela.plt')
            continue
        if not current:
            continue
        words=line.split()
        if len(words)<4 or not words[2].startswith('R_X86_64_'):
            continue
        slot=int(words[0],16)
        if words[2] in ('R_X86_64_GLOB_DAT','R_X86_64_JUMP_SLOT') and len(words)>4:
            relocations[slot]=('symbol',words[4])
        elif words[2]=='R_X86_64_RELATIVE':
            relocations[slot]=('address',int(words[3],16))
    return segments,relocations


def got_ref(table, address, operand):
    segments,relocations=table
    _,expected,name,_=operand
    material=relocations.get(address)
    if material:
        if material == ('symbol',name) or material == ('address',expected) and expected:
            return name
        return None
    for start,data in segments:
        if start <= address <= start+len(data)-8:
            stored=int.from_bytes(data[address-start:address-start+8],'little')
            if expected and stored==expected:
                return name
    return None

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
        for stage in ("isolated","record"):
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
            groups = get("nm","-nS","--defined-only",exe).splitlines()
            wanted = ("writeATT32Vex3Lane","decodeATTExtra32","x86_i386_modrm_plans","writeVex32Memory","__wrap_X86_decodeATT32VectorMiss")
            placements[stage]={x[3]:[int(x[0],16),int(x[1],16)]
                               for x in (line.split() for line in groups)
                               if len(x)==4 and x[3].split('.')[0] in wanted}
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
            region_bytes={}
            payload = exe.read_bytes()
            for line in get("objdump","-h",exe).splitlines():
                columns=line.split()
                if len(columns)<7 or columns[1] not in (".text",".rodata",".data.rel.ro",".cs_arm_detail_init",".cs_aarch64_detail_init"):
                    continue
                name=columns[1]
                size, address, offset = (int(columns[i],16) for i in (2,3,5))
                data = payload[offset:offset+size]
                assert len(data) == size
                sections[name] = dict(address=address,size=size,sha256=sha(data))
                region_bytes[name]=data
            if isa=="x86_64":
                slots[stage]=got_entries(exe)
                relocations=relocation_map(exe,sections)
                qualified[stage]={name:(sections[name]['address'],region_bytes[name],relocations[name])
                                  for name in relocations}
            objects={name:sha(sp.check_output(["ar","p",str(library),name])) for name in get("ar","t",library).splitlines()}
            result[stage] = dict(executable=sha(exe.read_bytes()), archive=sha(library.read_bytes()),
                                 access=sha(access.read_bytes()), output=rec, loads=loads,sections=sections,objects=objects)
        assert len({z["output"] for z in result.values()})==1
        if isa=="aarch64":
            assert result["record"] == result["isolated"]
        else:
            before,after = (result[tag]["sections"] for tag in ("isolated","record"))
            old,new = (placements[k] for k in ("isolated","record"))
            save("placement",dict(symbols=placements,before=before,after=after))
            assert "__wrap_X86_decodeATT32VectorMiss" not in old and "__wrap_X86_decodeATT32VectorMiss" in new
            assert all(old[n] == new[n] for n in ("writeATT32Vex3Lane","x86_i386_modrm_plans","writeVex32Memory")), (old,new)
            regions={name:effective_changes(name,before_region,qualified["record"][name],
                                           {n:(v['size'],after[n]['size']) for n,v in before.items()}, slots)
                     for name,before_region in qualified["isolated"].items()}
            save('effective',regions)
            assert all(x['complete'] for x in regions.values())
            assert before[".rodata"]["address"]==after[".rodata"]["address"]
            assert before[".text"]["address"] == after[".text"]["address"]
            assert all(before[n]['size']==after[n]['size'] for n in before)
            previous=result["isolated"]["objects"]
            changed=result["record"]["objects"]
            assert previous.keys()==changed.keys()
            assert {k for k in previous if previous[k]!=changed[k]}=={"cs.c.o","X86Vex32Output.c.o"}


        save("complete", dict(complete=True, isa=isa, source=meta, result=result, tests=1))
    finally:
        bytes_to_remove = sum(f.stat().st_size for f in w.rglob("*") if f.is_file())
assert not w.exists()
save("cleanup", dict(removed=True, bytes=bytes_to_remove))

