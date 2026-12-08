#ifndef CS_X86_TEXT_SIZE_H
#define CS_X86_TEXT_SIZE_H

#include <stddef.h>
#include <string.h>
#include <capstone/capstone.h>

#if defined(__x86_64__) && defined(__SSE2__) && defined(__GNUC__)
#include <emmintrin.h>

/* Each operand field occupies complete 32-byte blocks. The paired loads stay
 * inside it, including when a record ends on a protected page boundary. */
static inline unsigned int x86TextNulls32(const char *text)
{
    const __m128i zero = _mm_setzero_si128();
    const __m128i first = _mm_loadu_si128((const __m128i_u *)(const void *)text);
    const __m128i second = _mm_loadu_si128((const __m128i_u *)(const void *)(text + 16));
    const unsigned lo = (unsigned)_mm_movemask_epi8(_mm_cmpeq_epi8(first, zero));
    const unsigned hi = (unsigned)_mm_movemask_epi8(_mm_cmpeq_epi8(second, zero));
    return lo | (hi << 16);
}

static inline size_t x86TextSize(const char *text, size_t capacity)
{
    for (size_t off = 0; off < capacity; off += 32) {
        const unsigned int zeroes = x86TextNulls32(text + off);
        if (zeroes)
            return off + (unsigned int)__builtin_ctz(zeroes);
    }
    return capacity;
}
#else
static inline size_t x86TextSize(const char *text, size_t capacity)
{
    const char *end = (const char *)memchr(text, 0, capacity);
    return end ? (size_t)(end - text) : capacity;
}
#endif

/* Private static-client helper. Read the existing public buffers in place. */
static inline void X86_textSize(const cs_insn *insn, size_t *mnemonic, size_t *operands)
{
    *mnemonic = x86TextSize(insn->mnemonic, sizeof(insn->mnemonic));
    *operands = x86TextSize(insn->op_str, sizeof(insn->op_str));
}

#endif
