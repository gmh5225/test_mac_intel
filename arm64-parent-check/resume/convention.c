/* Windows ARM64 return register on resuming an ordinary local unwind
 * and a local unwind requested from a termination handler. */
#include <stdint.h>
#ifndef LOCAL
#include <windows.h>
#include <stdio.h>
#else
void RaiseException(unsigned,unsigned,unsigned,void*);
int printf(const char*,...);
int fflush(void*);
#endif
#pragma comment(lib, "vcruntime.lib")
void _local_unwind(void *frame, void *address);
static void *saved_frame,*saved_target;
static volatile unsigned from_handler,visits;
__declspec(noinline) void body(void *frame,void *target) {
    saved_frame=frame;saved_target=target;
    if (from_handler) RaiseException(0xE0410223,0,0,0);
    else _local_unwind(frame,target);
}
__declspec(noinline) void finally_test(unsigned char abnormal,void *frame) {
    ++visits;
    if (from_handler && abnormal && visits==1) _local_unwind(saved_frame,saved_target);
}
__attribute__((naked)) uint64_t unwind_result(void) {
    __asm__ volatile (
        ".seh_proc unwind_result\n"
        "stp x29, x30, [sp, #-32]!\n"
        ".seh_save_fplr_x 32\n"
        "mov x29, sp\n"
        ".seh_set_fp\n"
        ".seh_endprologue\n"
        "add x0, sp, #32\n"
        "adr x1, resume_test\n"
        "protected_call:\n"
        "bl body\n"
        "nop\n"
        "end_call:\n"
        "mov x0, #77\n"
        "resume_test:\n"
        ".seh_startepilogue\n"
        "ldp x29, x30, [sp], #32\n"
        ".seh_save_fplr_x 32\n"
        ".seh_endepilogue\n"
        "ret\n"
        ".seh_handler __C_specific_handler, @except, @unwind\n"
        ".seh_handlerdata\n"
        ".long 1\n.long (protected_call)@IMGREL\n.long (end_call)@IMGREL\n"
        ".long (finally_test)@IMGREL\n.long 0\n"
        ".text\n.seh_endproc\n");
}
int main(void) {
    for(unsigned i=0;i<64;++i) {
        from_handler=i&1; visits=0;
        volatile unsigned caught=0;
        volatile uint64_t result=0xabc;
        __try {result=unwind_result();}
        __except(1) {caught=1;}
        if (i<2 || caught || result || visits!=1) {
            printf("case %u value %llx visits %u caught %u\n",i,result,visits,caught);
            fflush(0);
        }
        if (caught || result || visits!=1) return 1;
    }
    printf("RESUME OK 64 checks\n");
    return 0;
}
