.intel_syntax noprefix
.text
.p2align 4
.globl observe_range_stack
.seh_proc observe_range_stack
observe_range_stack:
  push rbp
  .seh_pushreg rbp
  sub rsp, 64
  .seh_stackalloc 64
  mov rbp, rsp
  .seh_setframe rbp, 0
  .seh_endprologue
  .seh_handler __C_specific_handler, @except, @unwind
  mov [rbp + 48], rdx
  mov [rdx], rsp
  mov eax, ecx
.Lprotected:
  sub rsp, rax
  mov [rdx + 8], rsp
  mov ecx, 0xe0001287
  xor edx, edx
  xor r8d, r8d
  xor r9d, r9d
  call qword ptr [rip + __imp_RaiseException]
  nop
.Lendprotected:
  mov eax, 0
  jmp .Lreturn
.Lexcept:
  mov r10, [rbp + 48]
  mov [r10 + 16], rsp
  mov [r10 + 24], rbp
  mov eax, 1
.Lreturn:
  lea rsp, [rbp + 64]
  pop rbp
  ret
.seh_handlerdata
  .long 1
  .rva .Lprotected, .Lendprotected
  .long 1
  .rva .Lexcept
.text
.seh_endproc
