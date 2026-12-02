"""Compare the public records, register access, failure state and cursor at guarded input ends."""
import json,subprocess as sp
def measure(r,w,src,build,lib,stage,cases,save):
    path=w/(stage+'-abi.so')
    def cmd(*args):return sp.check_output(args,text=True).strip()
    cmd('clang','-shared','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',path)
    if stage=='base':
        cmd('clang++','-std=c++17','-O2','-I',src/'include',r/'domain.cpp','-ldl','-o',w/'public-records')
        return
    values=list(map(int,cmd(w/'public-records',w/'base-abi.so',path).split()))
    assert values==json.loads((r/'domain-reference.json').read_bytes()),values
    save('public-records',values);save('public-records-'+stage,values)

