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
#include <stdbool.h>
#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */


uint32_t sub_1400024E0(void*, void*);
/* neverd.image: 0x140001000 (original loaded image storage) */
extern uint8_t unk_140001000[28716];
extern void RaiseException(uint32_t, uint32_t, uint32_t, const uintptr_t *);
/* neverd.analysis-only: recovered Windows SEH/C++ as readable C. */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__C_specific_handler
 * code=[0x140001050, 0x1400010A3), unwind=0x1400038C8
 * seh.scope[0]: filter [0x140001060, 0x140001086) filter_or_finally=0x1400024E0 handler=0x140001086 continuation=0x140001086, status=complete
 */
uint32_t sub_140001050(uint32_t arg0) {
    uint32_t ld0;
    void* memptr57_pre_phi2;
    uint32_t v3;
    _Alignas(16) struct {
        uint8_t gap0[48];
        uint32_t var_m18;
        uint8_t gap34[28];
        uint32_t var_8;
        uint8_t gap54[68];
    } frame0;

L_frame_setup:
    frame0.var_8 = arg0;
    frame0.var_m18 = 0;
    goto L_bb_1;
L_bb_1:
    __try {
        ld0 = *((uint32_t volatile*)(&frame0.var_8));
        if (((unsigned)ld0 == 7)) {
            goto L_bb_2;
        } else {
            goto L_bb_3;
        }
L_bb_2:
        RaiseException(-532541439, 0, 0, 0);
        goto L_bb_3;
L_bb_3:
        frame0.var_m18 = -100;
        memptr57_pre_phi2 = &frame0.var_m18;
        goto L_bb_5;
    } __except (sub_1400024E0(GetExceptionInformation(), (void *)((char *)&frame0 + 16))) {
        v3 = GetExceptionCode();
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m18 = 0x29;
    memptr57_pre_phi2 = &frame0.var_m18;
    goto L_bb_5;
L_bb_5:
    { uint32_t image_bits5 = frame0.var_m18;
        for (unsigned image_byte6 = 0; image_byte6 < 4; ++image_byte6)
            ((volatile uint8_t*)(unk_140001000 + 16608))[image_byte6] = ((const uint8_t*)&image_bits5)[image_byte6];
    }
    return (frame0.var_m18 + 1);
}


uint32_t sub_1400024E0(void *info, void *frame) {
  if (info != &destination || *(const uint32_t *)((const char *)frame + 64) != 7) __builtin_trap();
  ++filters; return 1;
}
uint8_t unk_140001000[28716];
int main(void) {
  const uint32_t inputs[] = {0, 1, 7, 0xffffffff};
  for (raising = 0; raising < 2; ++raising)
    for (unsigned i = 0; i < 4; ++i) {
      calls = filters = 0;
      uint32_t result = sub_140001050(inputs[i]), observed;
      memcpy(&observed, unk_140001000 + 16608, sizeof(observed));
      unsigned caught = raising && inputs[i] == 7;
      uint32_t expected = caught ? 41u : (uint32_t)-100;
      if (result != expected + 1 || observed != expected ||
          calls != (inputs[i] == 7) || filters != caught) return 1;
    }
  return 0;
}
