"""Run the matched table comparisons after the data copy has finished."""
import json
import os
import shutil
from att_tables import compare, modify

def run(r,nd,cs,build,binary,t,cases,records,m,save,command,git):
    if os.uname().machine!='x86_64':
        return
    git(cs,'restore','--source','HEAD','--worktree','--staged','--','.')
    command(['git','apply','--index',r/'base.patch'],'restore-ifma-to-study',cs)
    assert git(cs,'write-tree')==m['base']['tree']
    modify(cs)
    p=nd/'capstone-product.cpp'
    s=p.read_text();mark='  const auto wall_start = '
    assert s.count(mark)==1
    warm='''  if (std::getenv("CAPSTONE_ATT_DATA_VIEW")) {
    const uint8_t xmm_move[] = {0x0f,0x28,0xc1};
    neverd::DecodedInsn first{};
    const int n = mode==2 ? decoder.decodeOne(xmm_move,3,0x1000,first) :
                            decoder.decodeOneLight(xmm_move,3,0x1000,first);
    if (!att || n!=3 || !first.Raw || !strstr(first.Raw->op_str,"%xmm")) return 8;
  }
'''
    p.write_text(s.replace(mark,warm+mark))
    command(['cmake','--build',build,'--target','capstone-product','--parallel','4'],'build-warmed-table-control',nd)
    shutil.copy2(binary,t/'study.exe')
    layouts={stage:json.loads((r.parent/'product-evidence'/('table-addresses-'+stage+'.json')).read_bytes()) for stage in ('shipping','base')}
    n=compare(t,cases,layouts,records,lambda name,v:save('warmed-'+name,v))
    assert n==12
    save('warmed-complete',dict(complete=True,count=n,warm_before_process_clock=True))

