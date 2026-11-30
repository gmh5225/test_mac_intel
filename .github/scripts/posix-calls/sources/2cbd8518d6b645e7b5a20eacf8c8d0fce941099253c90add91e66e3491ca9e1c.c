#if defined(_MSC_VER) && !defined(__clang__)
#pragma fp_contract(off)
#elif defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize ("fp-contract=off")
#else
#pragma STDC FP_CONTRACT OFF
#endif

#define _GNU_SOURCE 1
#include <stdint.h>
#include <unistd.h>

#ifndef NEVERD_SOURCE_ND_RECORD_R2_F_F_E
#define NEVERD_SOURCE_ND_RECORD_R2_F_F_E
struct nd_record_r2_f_f_e {
    float field_0;
    float field_1;
};
_Static_assert(sizeof(struct nd_record_r2_f_f_e) == 8, "source record size");
_Static_assert(_Alignof(struct nd_record_r2_f_f_e) == 4, "source record alignment");
_Static_assert(__builtin_offsetof(struct nd_record_r2_f_f_e, field_0) == 0, "source record offset");
_Static_assert(__builtin_offsetof(struct nd_record_r2_f_f_e, field_1) == 4, "source record offset");
#endif
extern struct nd_record_r2_f_f_e shared_hfa(int64_t, float);

/* neverd.entry: 0x10000 */
int32_t known_hfa_input(void) {
    struct nd_record_r2_f_f_e t15;

    t15 = shared_hfa((uint64_t)7, 5.0f);
    return (int32_t)__builtin_bit_cast(uint32_t, (float)((t15).field_0 + (t15).field_1));
}

/* neverd.entry: 0x10040 */
int32_t missing_hfa_input(int32_t arg0) {
    struct nd_record_r2_f_f_e t16;
    float v2;
    uint32_t v3;

    if (arg0) {
        getuid();
    } else {
        getuid();
    }
    t16 = shared_hfa((uint64_t)7, __builtin_bit_cast(float, (uint32_t)((uint32_t)(__builtin_trap(), 0 /* no recovered semantics at 0x10060 */))));
    v2 = (t16).field_0;
    v3 = __builtin_bit_cast(uint32_t, (float)(v2 + (t16).field_1));
    return v3;
}

typedef int64_t hfa_word;

__typeof__(shared_hfa(0, 0.0f)) shared_hfa(hfa_word integer, float value) {
  __typeof__(shared_hfa(0, 0.0f)) result;
  float fields[2] = {(float)(int32_t)integer, value};
  __builtin_memcpy(&result, fields, sizeof(fields));
  return result;
}

#include <signal.h>
#include <stdlib.h>
static void expected_trap(int sig) { _Exit(0); }
int main(void) {
  if ((uint32_t)known_hfa_input() != UINT32_C(0x41400000)) return 1;
  signal(SIGILL, expected_trap);
#ifdef SIGTRAP
  signal(SIGTRAP, expected_trap);
#endif
  missing_hfa_input(0);
  return 2;
}
