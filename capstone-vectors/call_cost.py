from collections import defaultdict
from pathlib import Path
import hashlib
import json
import platform
import re
import shutil
import subprocess as sp

from pe_vectors import prepare


def execute(*args):
    return sp.check_output(args, text=True).strip()


def measured_source(r, w, name):
    code = (r/name).read_text()
    call = '    Result timed=run(reps);'
    assert code.count(call) == 1
    code = '#include <valgrind/callgrind.h>\n' + code.replace(call, '    CALLGRIND_ZERO_STATS;\n' + call + '\n    CALLGRIND_DUMP_STATS_AT("measured decode");')
    f = w/name
    f.write_text(code)
    return f


def cost(w,args):
    native = list(map(int,execute(*args).split()))
    dump = w/'callgrind'
    row = list(map(int,execute('valgrind','--quiet','--tool=callgrind','--instr-atstart=yes',
                 '--callgrind-out-file='+str(dump),'--log-file='+str(w/'valgrind.log'),*args).split()))
    assert native[2:] == row[2:] and row[2] > 0
    profile, = [f for f in w.glob('callgrind.*') if 'measured decode' in f.read_text()[:4000]]
    names = {}; counts = defaultdict(int); current = ''; positions = 1; arc = False; total = 0
    for line in profile.read_text().splitlines():
        if line.startswith('positions:'):
            positions = len(line.split())-1
        elif line.startswith('totals:'):
            total = int(line.split()[1])
        elif line.startswith(('fn=','cfn=')):
            key = line.split('=',1)[1]
            match = re.fullmatch(r'\((\d+)\)(?: (.+))?',key)
            if match:
                key = match[1]
                if match[2]: names[key] = match[2]
            if line.startswith('fn='): current = key
        elif line.startswith(('calls=','jump=','jcnd=')):
            arc = True
        elif re.match(r'^[0-9*+-]',line):
            fields = line.split()
            if not arc and len(fields)>positions: counts[current] += int(fields[positions])
            arc = False
    assert 0 < total == sum(counts.values())
    top = sorted(([v,names.get(k,k).replace(str(w),'<build>')] for k,v in counts.items() if v),reverse=True)
    profile.unlink(); dump.unlink()
    return dict(domain=row[2:5],output=row[5],total=total,per_record=round(total/row[2],3),functions=top)


