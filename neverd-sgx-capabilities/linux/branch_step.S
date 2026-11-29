/* Fixed x64 user-mode instruction sites traced only by this fixture's parent. */
    .text
    .globl step_start, step_entry, step_target, rsm_entry
    .type step_start,@function
step_start:
    int3
step_entry:
    nop
    jmp .Ltarget
    ud2
step_target:
.Ltarget:
    int3
rsm_entry:
    rsm
    ret
    .size step_start, .-step_start
    .section .note.GNU-stack,"",@progbits
