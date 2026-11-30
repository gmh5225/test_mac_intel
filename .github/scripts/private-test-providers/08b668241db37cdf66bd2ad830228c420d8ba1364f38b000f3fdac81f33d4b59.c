#include <stdint.h>
#include <string.h>
#include <setjmp.h>
static jmp_buf destination;
static unsigned raising, calls, filters;
static char parent_frame;
#define __try if (setjmp(destination) == 0)
#define __except(filter) else if (filter)
#define GetExceptionInformation() (&destination)
#define GetExceptionCode() 0xe0421001u
void *test_parent_frame(void) __asm__("llvm.localaddress");
void *test_parent_frame(void) { return &parent_frame; }
static void RaiseException(uint32_t code, uint32_t flags, uint32_t count,
                           const uintptr_t *args) {
  if (code != 0xe0421001u || flags || count || args) __builtin_trap();
  ++calls;
  if (raising) longjmp(destination, 1);
}

uint32_t sub_140001E50(void*, void*);
_Alignas(16) static uint8_t unk_140003000[304];
_Alignas(16) static uint8_t unk_140003000[304] = {[0] = 255, [1] = 255, [2] = 255, [3] = 255, [4] = 1, [8] = 255, [9] = 255, [10] = 255, [11] = 255, [12] = 255, [13] = 255, [14] = 255, [15] = 255, [16] = 1, [20] = 2, [26] = 8, [35] = 2, [64] = 50, [65] = 162, [66] = 223, [67] = 45, [68] = 153, [69] = 43, [128] = 205, [129] = 93, [130] = 32, [131] = 210, [132] = 102, [133] = 212, [134] = 255, [135] = 255, [144] = 1};
extern void RaiseException(uint32_t, uint32_t, uint32_t, const uintptr_t *);
/* neverd.analysis-only: recovered Windows SEH/C++ as readable C. */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__C_specific_handler
 * code=[0x1400011C0, 0x1400011FD), unwind=0x1400027C4
 * seh.scope[0]: filter [0x1400011C4, 0x1400011E7) filter_or_finally=0x140001E50 handler=0x1400011E7 continuation=0x1400011E7, status=complete
 */
uint32_t sub_1400011C0(uint32_t arg0) {
    uint32_t EAX_7_01;
    uint32_t v2;

    extern void *llvm_localaddress4(void) __asm__("llvm.localaddress");
    void *seh_parent_frame3 = llvm_localaddress4();
L_frame_setup:
    goto L_bb_1;
L_bb_1:
    __try {
        if (((uint8_t)((arg0 != 7)) != (uint8_t)(0))) {
            goto L_seh_try_end_0_1;
        } else {
            goto L_bb_2;
        }
L_bb_2:
        RaiseException(3762425857, 0, 0, 0);
        goto L_seh_try_end_0_1;
    } __except (sub_140001E50(GetExceptionInformation(), seh_parent_frame3)) {
        v2 = GetExceptionCode();
        goto L_bb_4;
    }
L_bb_4:
    EAX_7_01 = 0x29;
    goto L_bb_5;
L_seh_try_end_0_1:
    __try {
        EAX_7_01 = -100;
        goto L_bb_5;
    } __except (sub_140001E50(GetExceptionInformation(), seh_parent_frame3)) {
        v2 = GetExceptionCode();
        goto L_bb_4;
    }
L_bb_5:
    { uint32_t image_bits5 = EAX_7_01;
        for (unsigned image_byte6 = 0; image_byte6 < 4; ++image_byte6)
            ((volatile uint8_t*)(unk_140003000 + 160))[image_byte6] = ((const uint8_t*)&image_bits5)[image_byte6];
    }
    return (EAX_7_01 + 1);
}


uint32_t sub_140001E50(void *info, void *frame) {
  if (info != &destination || frame != &parent_frame) __builtin_trap();
  ++filters; return 1;
}
int main(void) {
  const uint32_t inputs[] = {0, 1, 7, 0xffffffff};
  for (raising = 0; raising < 2; ++raising)
    for (unsigned i = 0; i < 4; ++i) {
      calls = filters = 0;
      uint32_t result = sub_1400011C0(inputs[i]), observed;
      memcpy(&observed, unk_140003000 + 160, sizeof(observed));
      unsigned caught = raising && inputs[i] == 7;
      uint32_t expected = caught ? 41u : (uint32_t)-100;
      if (result != expected + 1 || observed != expected ||
          calls != (inputs[i] == 7) || filters != caught) return 1;
    }
  return 0;
}
