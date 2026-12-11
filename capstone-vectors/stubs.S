.section .cs_text_branch_near,"ax",@progbits
.globl cs_probe_text_near
.hidden cs_probe_text_near
.type cs_probe_text_near,@function
.p2align 4
cs_probe_text_near:
.fill 96, 1, 0x90
.size cs_probe_text_near, .-cs_probe_text_near

.section .cs_text_branch_late,"ax",@progbits
.globl cs_probe_text_late
.hidden cs_probe_text_late
.type cs_probe_text_late,@function
.p2align 4
cs_probe_text_late:
.fill 96, 1, 0x90
.size cs_probe_text_late, .-cs_probe_text_late

.section .note.GNU-stack,"",@progbits
