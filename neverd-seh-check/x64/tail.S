.text
.globl run_tail
run_tail:
  subq $56, %rsp
  movq %rcx, 40(%rsp)
  movq $0x1357, 32(%rsp)
  leaq -8(%rsp), %r10
  leaq .Lresume(%rip), %r11
  movq $0x2222, %rcx
  movq $0x3333, %rdx
  movq $0x4444, %r8
  movq $0x5555, %r9
  movq %rcx, %xmm0
  leaq .Ltest(%rip), %rax
  callq *40(%rsp)
.Lresume:
  addq $56, %rsp
  retq

.globl initial_dispatch
initial_dispatch:
  jmpq *%rax

.globl replacement_dispatch
replacement_dispatch:
  movl $1, dispatch_observed(%rip)
  jmpq *%rax

.Ltest:
  cmpq %rsp, %r10
  jne .Lfail
  cmpq (%rsp), %r11
  jne .Lfail
  cmpq $0x1357, 40(%rsp)
  jne .Lfail
  leaq .Ltest(%rip), %r10
  cmpq %r10, %rax
  jne .Lfail
  cmpq $0x2222, %rcx
  jne .Lfail
  cmpq $0x3333, %rdx
  jne .Lfail
  cmpq $0x4444, %r8
  jne .Lfail
  cmpq $0x5555, %r9
  jne .Lfail
  movq %xmm0, %r10
  cmpq %rcx, %r10
  jne .Lfail
  movl $1, %eax
  retq
.Lfail:
  xorl %eax, %eax
  retq
