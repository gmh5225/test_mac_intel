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
static inline size_t x86TextSizeAlignedTail(const char *text, size_t capacity)
{
    size_t offset = 0;
    for (; capacity - offset >= 32; offset += 32) {
        const unsigned int lo = x86TextNulls32(text + offset);
        if (lo)
            return offset + (unsigned int)__builtin_ctz(lo);
    }
    const __m128i chunk = _mm_loadu_si128((const __m128i_u *)(const void *)(text + offset));
    const unsigned equal = (unsigned)_mm_movemask_epi8(_mm_cmpeq_epi8(chunk, _mm_setzero_si128()));
    return offset + (unsigned int)__builtin_ctz(equal | 0x10000u);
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
#if defined(SHORT_TEXT_SIZE) && defined(__x86_64__) && defined(__SSE2__) && defined(__GNUC__)
    const __m128i zero = _mm_setzero_si128();
    const __m128i m = _mm_loadu_si128((const __m128i_u *)(const void *)insn->mnemonic);
    const __m128i o = _mm_loadu_si128((const __m128i_u *)(const void *)insn->op_str);
    const unsigned int vm = (unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(m, zero));
    const unsigned int vo = (unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(o, zero));
    *mnemonic = vm ? (unsigned int)__builtin_ctz(vm) :
                    16u + (unsigned int)__builtin_ctz(
                        0x10000u | (unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(
                            _mm_loadu_si128((const __m128i_u *)(const void *)(insn->mnemonic + 16)), zero)));
    *operands = vo ? (unsigned int)__builtin_ctz(vo) :
                    16u + x86TextSizeAlignedTail(insn->op_str + 16, sizeof(insn->op_str) - 16);
#else
    *mnemonic = x86TextSize(insn->mnemonic, sizeof(insn->mnemonic));
    *operands = x86TextSize(insn->op_str, sizeof(insn->op_str));
#endif
}

#endif
