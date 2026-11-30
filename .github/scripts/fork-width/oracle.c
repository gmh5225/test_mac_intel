#include <stdint.h>
#include <stdio.h>
#include <string.h>

extern uint64_t after_patch(void *bank, const void *context);

int main(void) {
  uint64_t sequence = UINT64_C(0x38f1aa631cd58e47);
  for (unsigned k = 0; k < 4096; ++k) {
    unsigned char bank[64], expected[64], context[12], saved_context[12];
    unsigned offset = 1 + k % 16;
    unsigned context_offset = k % 8;
    uint64_t seed = sequence;
    uint32_t input = k ? (uint32_t)(sequence >> 23) : UINT32_C(0x100);
    for (unsigned j = 0; j < sizeof bank; ++j)
      bank[j] = (unsigned char)(j * 71 + k * 13);
    for (unsigned j = 0; j < sizeof context; ++j)
      context[j] = (unsigned char)(j * 19 + k);
    memcpy(bank + offset, &seed, sizeof seed);
    memcpy(context + context_offset, &input, sizeof input);
    memcpy(expected, bank, sizeof bank);
    memcpy(saved_context, context, sizeof context);

    uint64_t sum = seed + 19;
    uint16_t half = (uint16_t)(seed >> 37);
    unsigned char *out = expected + offset + 8;
    memcpy(out, &sum, sizeof sum);
    memcpy(out, &input, sizeof input);
    memcpy(out + 2, &half, sizeof half);
    out[6] = (unsigned char)seed;
    uint64_t result;
    memcpy(&result, out, sizeof result);
    uint64_t actual = after_patch(bank + offset, context + context_offset);
    if (actual != result || memcmp(bank, expected, sizeof bank) ||
        memcmp(context, saved_context, sizeof context)) {
      fprintf(stderr, "case=%u expected=%016llx actual=%016llx\n", k,
              (unsigned long long)result, (unsigned long long)actual);
      return 2;
    }
    sequence = sequence * UINT64_C(6364136223846793005) + UINT64_C(1442695040888963407);
  }
  puts("4096 native x86-64 cases passed");
  return 0;
}
