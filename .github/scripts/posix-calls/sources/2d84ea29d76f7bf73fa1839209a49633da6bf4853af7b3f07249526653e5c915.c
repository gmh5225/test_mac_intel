#define _GNU_SOURCE 1
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>

#if defined(_MSC_VER) && !defined(__clang__)
#pragma fp_contract(off)
#elif defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize ("fp-contract=off")
#else
#pragma STDC FP_CONTRACT OFF
#endif


#ifndef NEVERD_C_AGGREGATE_5184f5378d9bd602ee8b37da6bc3804e
#define NEVERD_C_AGGREGATE_5184f5378d9bd602ee8b37da6bc3804e
struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e {
    float field_0;
    float field_1;
};
#endif
_Static_assert(sizeof(struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e) == 8, "LLVM aggregate size");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e, field_0) == 0, "LLVM aggregate field offset");
_Static_assert(__builtin_offsetof(struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e, field_1) == 4, "LLVM aggregate field offset");

uint64_t known_hfa_input();
uint64_t missing_hfa_input(uint32_t arg0);
struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e shared_hfa(uint32_t arg0, float arg1);

uint64_t known_hfa_input() {
    struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e call0;
    float v1;
    float v2;
    uint32_t v3;

    call0 = shared_hfa(7, 5.0E+0f);
    v1 = (call0).field_0;
    v2 = (call0).field_1;
    v3 = 0;
    { float bitcast_source4 = (v1 + v2);
        __builtin_memcpy(&v3, &bitcast_source4, 4);
    }
    return (uint64_t)((uint32_t)(v3));
}

uint64_t missing_hfa_input(uint32_t arg0) {
    uint8_t v0_known1 = 0;
    uint64_t call202;
    uint32_t v0;
    float v3;
    struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e call244;
    float v5;
    float v6;
    uint32_t v7;

    call202 = getuid();
    v0_known1 = 0;
    v3 = 0;
    { uint32_t bitcast_source8 = (v0_known1 ? v0 : (__builtin_trap(), 0 /* no recovered machine state (source address unavailable) */));
        __builtin_memcpy(&v3, &bitcast_source8, 4);
    }
    call244 = shared_hfa(7, v3);
    v5 = (call244).field_0;
    v6 = (call244).field_1;
    v7 = 0;
    { float bitcast_source9 = (v5 + v6);
        __builtin_memcpy(&v7, &bitcast_source9, 4);
    }
    return (uint64_t)((uint32_t)(v7));
}

struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e shared_hfa(uint32_t arg0, float arg1) {
    struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e v0;
    struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e v1;

    v0 = (struct neverd_aggregate_5184f5378d9bd602ee8b37da6bc3804e){0};
    v0.field_0 = (float)((int32_t)(arg0));
    v1 = v0;
    v1.field_1 = arg1;
    return v1;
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
