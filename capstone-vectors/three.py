import hashlib
import json
import shlex
import subprocess as sp


def group(root, work, source, build, library, iced, flags, save, config, cases):
    spec = json.loads((root / 'source.json').read_bytes())
    git = lambda *args: sp.check_output(['git', '-C', source, *args], text=True).strip()
    assert git('write-tree') == spec['base']['tree']
    sp.run(['cmake', '--build', build, '--target', 'capstone_static',
            'capstone_x86_printer_access', '--parallel', '4'], check=True)
    commands = json.loads((build / 'compile_commands.json').read_bytes())
    command, = [item for item in commands if item['file'].endswith('/X86PublicScan.c')]
    args = shlex.split(command['command'])
    argv = [str(root / 'census-source.c') if a == command['file'] else a for a in args]
    obj = work / 'census-scan.o'
    argv[argv.index('-o') + 1] = str(obj)
    argv.insert(-2, '-I' + str(source / 'arch/X86'))
    sp.run(argv, cwd=command['directory'], check=True)
    helper, = build.rglob('libcapstone_x86_printer_access.a')
    wrap = ['-Wl,--wrap=' + name for name in ('X86_get_op_access', 'X86_option', 'X86_postprinter',
            'X86_scanNativeBatch', 'X86_decodeRegisterFallback32', 'X86_decodeATT32VectorMiss',
            'X86_getInstructionAfterExtensions', 'X86_get_insn_id', 'cs_option')]
    elf = work / 'census'
    sp.run(['clang++', '-O2', '-std=c++17', '-I', source / 'include', root / 'census.cpp', obj,
            library, *flags, helper, *wrap, '-Wl,-T,' + str(source / 'arch/X86/X86PrinterAccess.ld'),
            '-o', elf], check=True)
    names = ('extension_or_map', 'rounding', 'shift', 'primary', 'masked_move',
             'plain_memory', 'fma', 'plain_register', 'canonical')
    report = {}
    for name in ('libmvec-amd64', 'putty-complete', 'openssl-expanded', 'putty-64-0.85'):
        _, data, idx, bits = cases[name + '/0']
        assert str(bits) == '64'
        rows = [list(map(int, row.split())) for row in sp.check_output([elf, data, idx], text=True).splitlines()]
        accepted, invalid = rows[0]
        routes = {names[k]: [total, failures] for k, total, failures in rows[1:10]}
        report[name] = dict(accepted=accepted, invalid=invalid, routes=routes,
                            canonical_by_opcode=sorted(rows[10:], key=lambda r: -(r[2] + r[3])),
                            sha256=hashlib.sha256(data.read_bytes()).hexdigest())
        assert accepted > 0 and sum(row[1] for row in routes.values()) <= invalid
        assert sum(r[2] + r[3] for r in rows[10:]) == routes['canonical'][0] - routes['canonical'][1]
    save('census', report)
    save('complete', dict(complete=True, source=spec))
