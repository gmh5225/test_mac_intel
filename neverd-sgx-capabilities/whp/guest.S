/* Original instructions for a private x86-64 WHP guest with no firmware. */
.text
.globl guest_start, guest_control, guest_btf, guest_rsm, guest_end
.globl btf_read_initial, btf_write_toggle, btf_read_toggle
.globl btf_write_restore, btf_read_restore

guest_start:
guest_control:
    movabsq $0x1122334455667788, %r8
    hlt

guest_btf:
    movl $0x1d9, %ecx
btf_read_initial:
    rdmsr
    movl %eax, %r8d
    movl %edx, %r9d
    xorl $2, %eax
btf_write_toggle:
    wrmsr
btf_read_toggle:
    rdmsr
    movl %eax, %r10d
    movl %edx, %r11d
    movl %r8d, %eax
    movl %r9d, %edx
btf_write_restore:
    wrmsr
btf_read_restore:
    rdmsr
    movabsq $0x6274665f646f6e65, %r14
    hlt

guest_rsm:
    rsm
    hlt
guest_end:
