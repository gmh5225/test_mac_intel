"""Instrument the completed public record in unscored images."""
import re
def instrument(body,mutate=False):
    def part(s):
        shape=None
        lines=[]
        for line in s.splitlines(keepends=True):
            match=re.fullmatch(r'case (\d+):\n',line)
            if match:shape=int(match[1])
            if 'return X86_DECODE_OPERANDS_READY;' in line:
                assert shape in (204,205,527)
                idx=(204,205,527).index(shape)
                lines.append('\textern unsigned long long probe_counts[4];\n')
                lines.append(f'\t++probe_counts[{idx}];\n')
                if mutate and shape==527:lines.append('\t++insn->modRMOffset;\n')
            lines.append(line)
        return ''.join(lines)
    reduce,full=body.split('\n#else\n')
    assert not re.search(r'^case \d+:',reduce,re.M)
    return reduce+'\n#else\n'+part(full)

