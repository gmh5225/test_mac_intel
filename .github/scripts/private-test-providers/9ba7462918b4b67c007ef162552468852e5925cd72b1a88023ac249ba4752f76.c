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

uint32_t sub_1400024E0(void*, void*);
_Alignas(16) static uint8_t unk_140005000[384];
/* "SEH probe failed: plain=%d guarded=%d\n" */
_Alignas(16) static uint8_t unk_140005000[384] = {[0] = 83, [1] = 69, [2] = 72, [3] = 32, [4] = 112, [5] = 114, [6] = 111, [7] = 98, [8] = 101, [9] = 32, [10] = 102, [11] = 97, [12] = 105, [13] = 108, [14] = 101, [15] = 100, [16] = 58, [17] = 32, [18] = 112, [19] = 108, [20] = 97, [21] = 105, [22] = 110, [23] = 61, [24] = 37, [25] = 100, [26] = 32, [27] = 103, [28] = 117, [29] = 97, [30] = 114, [31] = 100, [32] = 101, [33] = 100, [34] = 61, [35] = 37, [36] = 100, [37] = 10, [40] = 83, [41] = 69, [42] = 72, [43] = 32, [44] = 112, [45] = 114, [46] = 111, [47] = 98, [48] = 101, [49] = 32, [50] = 112, [51] = 97, [52] = 115, [53] = 115, [54] = 101, [55] = 100, [60] = 255, [61] = 255, [62] = 255, [63] = 255, [64] = 1, [72] = 255, [73] = 255, [74] = 255, [75] = 255, [76] = 255, [77] = 255, [78] = 255, [79] = 255, [80] = 1, [84] = 2, [90] = 8, [99] = 2, [128] = 50, [129] = 162, [130] = 223, [131] = 45, [132] = 153, [133] = 43, [192] = 205, [193] = 93, [194] = 32, [195] = 210, [196] = 102, [197] = 212, [198] = 255, [199] = 255, [208] = 1};
extern void RaiseException(uint32_t, uint32_t, uint32_t, const uintptr_t *);
/* neverd.analysis-only: recovered Windows SEH/C++ as readable C. */
/* neverd.exception: encoding=x64-unwind-v1, status=complete, personality=__C_specific_handler
 * code=[0x140001050, 0x1400010A3), unwind=0x1400038C8
 * seh.scope[0]: filter [0x140001060, 0x140001086) filter_or_finally=0x1400024E0 handler=0x140001086 continuation=0x140001086, status=complete
 */
uint32_t sub_140001050(uint32_t arg0) {
    uint32_t ld0;
    uint64_t RSP_4_02;
    uint32_t v3;
    _Alignas(16) struct {
        uint8_t gap0[48];
        uint32_t var_m18;
        uint8_t gap34[28];
        uint32_t var_8;
        uint8_t gap54[68];
    } frame0;

L_frame_setup:
    goto L_bb_0;
L_bb_0:
    frame0.var_8 = arg0;
    frame0.var_m18 = 0;
    goto L_bb_1;
L_bb_1:
    __try {
        ld0 = *((uint32_t volatile*)(&frame0.var_8));
        if (((uint8_t)(((unsigned)ld0 != 7)) != (uint8_t)(0))) {
            goto L_bb_3;
        } else {
            goto L_bb_2;
        }
L_bb_2:
        RaiseException(3762425857, 0, 0, 0);
        goto L_bb_3;
L_bb_3:
        frame0.var_m18 = -100;
        goto L_seh_try_end_0_1;
    } __except (sub_1400024E0(GetExceptionInformation(), (void *)((char *)&frame0 + 16))) {
        v3 = GetExceptionCode();
        goto L_bb_4;
    }
L_bb_4:
    frame0.var_m18 = 0x29;
    RSP_4_02 = (uint64_t)(uintptr_t)(((char*)&frame0 + 16));
    goto L_bb_5;
L_seh_try_end_0_1:
    __try {
        RSP_4_02 = (uint64_t)(uintptr_t)(((char*)&frame0 + 16));
        goto L_bb_5;
    } __except (sub_1400024E0(GetExceptionInformation(), (void *)((char *)&frame0 + 16))) {
        v3 = GetExceptionCode();
        goto L_bb_4;
    }
L_bb_5:
    { uint32_t image_bits5 = frame0.var_m18;
        for (unsigned image_byte6 = 0; image_byte6 < 4; ++image_byte6)
            ((volatile uint8_t*)(unk_140005000 + 224))[image_byte6] = ((const uint8_t*)&image_bits5)[image_byte6];
    }
    return (frame0.var_m18 + 1);
}


uint32_t sub_1400024E0(void *info, void *frame) {
  if (info != &destination || *(const uint32_t *)((const char *)frame + 64) != 7) __builtin_trap();
  ++filters; return 1;
}
int main(void) {
  const uint32_t inputs[] = {0, 1, 7, 0xffffffff};
  for (raising = 0; raising < 2; ++raising)
    for (unsigned i = 0; i < 4; ++i) {
      calls = filters = 0;
      uint32_t result = sub_140001050(inputs[i]), observed;
      memcpy(&observed, unk_140005000 + 224, sizeof(observed));
      unsigned caught = raising && inputs[i] == 7;
      uint32_t expected = caught ? 41u : (uint32_t)-100;
      if (result != expected + 1 || observed != expected ||
          calls != (inputs[i] == 7) || filters != caught) return 1;
    }
  return 0;
}
