from elftools.elf.elffile import ELFFile
import hashlib,re,subprocess as sp

def describe(path):
    with path.open('rb') as f:
        elf=ELFFile(f);sections={s.name:(s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()) for s in elf.iter_sections() if s['sh_flags']&2}
        syms=elf.get_section_by_name('.symtab')
        names=['cs_diag_decline','X86_writeAttPackedMemory32','X86_tryAttScalarOutput','cs_disasm_iter','X86_ATT_printInst','RISCV_getInstruction','PPC_LLVM_getInstruction','ARM_getInstruction']
        points={n:[v['st_value'],v['st_size']] for n in names for v in (syms.get_symbol_by_name(n) or [])}
    assert all(n in points for n in names)
    return dict(sha256=hashlib.sha256(path.read_bytes()).hexdigest(),sections=sections,symbols=points)

def branches(path,section,targets):
    row=re.compile(r'^\s*([0-9a-f]+):\s+((?:(?:[0-9a-f]{2}|[0-9a-f]{8})\s+)+)(?:callq?|jmpq?|bl|b)\s+(?:0x)?([0-9a-f]+)\s+<')
    out={}
    text=sp.check_output(['objdump','-d','-w','-j',section,path],text=True)
    for line in text.splitlines():
        m=row.match(line)
        if m and int(m[3],16) in targets:
            pc=int(m[1],16);size=len(''.join(m[2].split()))//2
            out[pc]=(pc+size,int(m[3],16))
    return out

def verify(routed_path,normal_path,info,normal,aliases):
    assert info['symbols']==normal['symbols']
    assert info['sections'].keys()==normal['sections'].keys()
    affected=[]
    dest=info['symbols']['cs_diag_decline'][0]
    old_targets={info['symbols'][name][0]:name for name in aliases}
    counts={name:0 for name in aliases};changed_bytes=0
    with routed_path.open('rb') as af, normal_path.open('rb') as bf:
        a,b=ELFFile(af),ELFFile(bf)
        for n,(address,size,digest) in info['sections'].items():
            assert (address,size)==normal['sections'][n][:2]
            if digest==normal['sections'][n][2]:continue
            sec=a.get_section_by_name(n);assert sec['sh_flags']&4,n
            orig=b.get_section_by_name(n).data();alt=sec.data()
            diff={address+i for i,(x,y) in enumerate(zip(orig,alt)) if x!=y};changed_bytes+=len(diff)
            old=branches(normal_path,n,set(old_targets));new=branches(routed_path,n,{dest});allowed=set()
            for pc,(end,to) in old.items():
                if pc in new and new[pc][0]==end:
                    counts[old_targets[to]]+=1
                    allowed.update(range(pc,end))
            assert diff and diff<=allowed,(n,len(diff),sorted(diff-allowed)[:3])
            affected.append(n)
    assert all(v>0 for v in counts.values()) and changed_bytes>0,(counts,affected)
    return dict(changed_bytes=changed_bytes,redirected_calls=counts,sections=affected)

