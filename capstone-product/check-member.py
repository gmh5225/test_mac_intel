from pathlib import Path
import subprocess as sp
import tempfile

from public_member import main


with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)

    def obj(name, body):
        source, output = work / (name + '.c'), work / (name + '.o')
        source.write_text(body)
        sp.run(['cc', '-O2', '-c', source, '-o', output], check=True)
        return output

    lib = obj('lib', '''int X86_disasmIterText(int x) { return x + 1; }
int X86_disasmOneText(int x) { return x + 2; }
int cs_disasm_iter(int x) { return x + 3; }
''')
    probe = obj('probe', '''extern int cs_disasm_iter(int);
int neverd_probe_public_iter(int v) { return cs_disasm_iter(v); }
int neverd_probe_public_one(int v) { return cs_disasm_iter(v); }
''')
    archive = work / 'libNeverDDecode.a'
    member, executable = work / 'public.o', work / 'check'
    for expression, original, reference in (
        ('X86_disasmIterText(v)', 1, 3),
        ('X86_disasmOneText(v)', 2, 3),
        ('X86_disasmIterText(v) + X86_disasmOneText(v)', 3, 6),
    ):
        caller = obj('Decoder.cpp', f'''extern int X86_disasmIterText(int), X86_disasmOneText(int);
int decode(int v) {{ return {expression}; }}''')
        sp.run(['ar', 'rcs', archive, caller], check=True)
        main(archive, member)
        for code, expected in [(caller, original), (member, reference)]:
            driver = obj('main', f'extern int decode(int); int main(void) {{ return decode(0) != {expected}; }}')
            sp.run(['cc', driver, code, probe, lib, '-o', executable], check=True)
            sp.run([executable], check=True)
