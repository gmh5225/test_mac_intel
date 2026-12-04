"""Match optimized source lines only if the measured object and debug sidecar agree."""
from collections import defaultdict
from pathlib import Path
import hashlib
import json
import re
import shlex
import subprocess as sp

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection


def sha(data):
    return hashlib.sha256(data).hexdigest()


def functions(path):
    with path.open('rb') as stream:
        elf = ELFFile(stream)
        symbols = elf.get_section_by_name('.symtab')
        out = {}
        for symbol in symbols.iter_symbols():
            if not symbol.name.startswith('cs_decode_full_insn') or symbol['st_info']['type'] != 'STT_FUNC':
                continue
            index = symbol['st_shndx']
            section = elf.get_section(index)
            start = symbol['st_value']
            length = symbol['st_size']
            data = section.data()[start:start + length]
            relocations = []
            for rel in elf.iter_sections():
                if not isinstance(rel, RelocationSection) or rel['sh_info'] != index:
                    continue
                table = elf.get_section(rel['sh_link'])
                for item in rel.iter_relocations():
                    offset = item['r_offset'] - start
                    if not 0 <= offset < length:
                        continue
                    target = table.get_symbol(item['r_info_sym'])
                    name = target.name
                    if target['st_info']['type'] == 'STT_SECTION':
                        name = elf.get_section(target['st_shndx']).name
                    relocations.append((offset, item['r_info_type'], name, item.entry.get('r_addend', 0)))
            out[symbol.name] = dict(section=section.name, offset=start, size=length, bytes=sha(data),
                                    relocations=sorted(relocations))
        assert out
        return out


def map_lines(work, build, lib, executable, assembly):
    command, = (c for c in json.loads((build/'compile_commands.json').read_bytes())
                if Path(c['file']).name == 'cs.c')
    args = command.get('arguments') or shlex.split(command['command'])
    original = work / 'released-cs.o'
    original.write_bytes(sp.check_output(['ar', 'p', lib, 'cs.c.o']))
    sidecar = work / 'cs-lines.o'
    args = list(args)
    args[args.index('-o') + 1] = str(sidecar)
    args.extend(['-gline-tables-only', '-gdwarf-4'])
    sp.run(args, cwd=command['directory'], check=True)
    a, b = functions(original), functions(sidecar)
    assert a.keys() == b.keys()
    with executable.open('rb') as f:
        symbols = ELFFile(f).get_section_by_name('.symtab')
        linked = {name: [(s['st_value'], s['st_size']) for s in symbols.get_symbol_by_name(name) or ()
                         if s['st_info']['type'] == 'STT_FUNC'] for name in a}
    report, by_pc = {}, {}
    for name, old in a.items():
        new = b[name]
        matches = all(old[k] == new[k] for k in ('size', 'bytes', 'relocations', 'section'))
        evidence = report[name] = dict(source_map_verified=matches, original=old, sidecar=new)
        pcs = {pc: pc - start for pc, (start, owner, _) in assembly.items() if owner == name}
        (start, length), = linked[name]
        assert length == old['size'] and start in pcs and pcs[start] == 0
        assert all(pc - offset == start for pc, offset in pcs.items())
        evidence['trailing_disassembly_offsets'] = [offset for offset in pcs.values() if offset >= length]
        pcs = {pc: offset for pc, offset in pcs.items() if offset < length}
        evidence['instructions'] = len(pcs)
        if not matches or not pcs:
            continue
        assert min(pcs.values()) == 0 and max(pcs.values()) < old['size']
        offsets = [value + new['offset'] for value in pcs.values()]
        cmd = ['addr2line', '-a', '-i', '-f', '-C', '-e', sidecar, '-j', new['section']]
        rows = sp.check_output(cmd, input=''.join(hex(k) + '\n' for k in offsets), text=True).splitlines()
        groups = defaultdict(list)
        address = None
        for row in rows:
            if re.fullmatch(r'0x[0-9a-fA-F]+', row):
                address = int(row, 16)
            else:
                assert address is not None
                groups[address].append(row)
        assert groups.keys() == set(offsets)
        for pc, offset in zip(pcs, offsets):
            stack = groups[offset]
            assert stack and len(stack) % 2 == 0
            frames = []
            for func, location in zip(stack[::2], stack[1::2]):
                match = re.match(r'^(.*):(\d+|\?)(?:\s|$)', location)
                if match:
                    frames.append((func, Path(match[1]).name, int(match[2]) if match[2].isdigit() else 0))
            by_pc[pc] = frames
    original.unlink()
    sidecar.unlink()
    return report, by_pc


def category(frames):
    # Pick the innermost named operation. A zero DWARF line is unattributable.
    for fn, file, line in frames:
        if fn == 'copy_insn_bytes':
            return 'instruction bytes'
        if fn.startswith(('MCInst_Init', 'MCOperand_Init')):
            return 'instruction initialization'
        if file != 'cs.c' or not line:
            continue
        if 1014 <= line <= 1026: return 'trim leading whitespace'
        if line == 1028: return 'instruction bytes'
        if 1029 <= line <= 1038: return 'postprinter and public fields'
        if 1040 <= line <= 1043: return 'clear text buffers'
        if 1044 <= line <= 1049: return 'copy and translate mnemonic'
        if 1050 <= line <= 1055: return 'find operand start'
        if 1056 <= line <= 1085: return 'known-length operand copy'
        if 1086 <= line <= 1090: return 'NUL-terminated operand copy'
        if 1092 <= line <= 1115: return 'custom mnemonic'
        if 1154 <= line <= 1216: return 'instruction initialization and mode dispatch'
        if 1217 <= line <= 1231: return 'decoder and public identifier'
        if 1232 <= line <= 1276: return 'printer and stream dispatch'
        if 1277 <= line <= 1281: return 'final identifier and return'
    return 'other or unmapped'

