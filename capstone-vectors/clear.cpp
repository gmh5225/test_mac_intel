// Benchmark-only control. All variants overwrite the EXACT same bytes, never learn
// about earlier instructions, and use the ordinary allocator and public APIs.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <immintrin.h>
#include <cstddef>
#include <capstone/capstone.h>

namespace {
constexpr unsigned size = offsetof(cs_detail,x86)+sizeof(cs_x86);
static_assert(size==624);
using Clear=void(*)(unsigned char*);
extern "C" void *__real_memset(void *,int,size_t);
__attribute__((noinline)) void stock(unsigned char *dst) {
    __real_memset(dst,0,size);
}
// The two exact SSE probes have identical write counts in opposite orders.
template<bool reverse>
__attribute__((noinline)) void clear16(unsigned char *dst){
    const __m128i zero=_mm_setzero_si128();
#pragma clang loop unroll(full)
    for (int i=0;i<size;i+=16) {
        _mm_storeu_si128((__m128i*)(dst+(reverse?size-16-i:i)),zero);
        asm volatile("":::"memory");
    }
}
// One head, one tail, and aligned stores covering the interior. The head
// and tail can overlap the interior, but no store reaches past the object.
__attribute__((noinline)) void aligned16(unsigned char *dst){
    const __m128i zero=_mm_setzero_si128();
    unsigned delta=16-(reinterpret_cast<uintptr_t>(dst)&15u);
    _mm_storeu_si128((__m128i*)dst,zero);
    _mm_storeu_si128((__m128i*)(dst+size-16),zero);
    asm volatile("":::"memory");
#pragma clang loop unroll(full)
    for (int i=0;i<size-16;i+=16) {
        _mm_store_si128((__m128i*)(dst+delta+i),zero);
        asm volatile("":::"memory");
    }
}
template<bool reverse>
__attribute__((noinline,target("avx2"))) void clear32(unsigned char *dst){
    const __m256i zero=_mm256_setzero_si256();
    _mm_storeu_si128((__m128i*)(dst+(reverse?size-16:0)),_mm_setzero_si128());
    asm volatile("":::"memory");
#pragma clang loop unroll(full)
    for (int i=0;i<size-16;i+=32) {
        _mm256_storeu_si256((__m256i*)(dst+(reverse?size-48-i:i+16)),zero);
        asm volatile("":::"memory");
    }
}
__attribute__((noinline,target("avx2"))) void aligned32(unsigned char *dst){
    const __m256i zero=_mm256_setzero_si256();
    unsigned delta=32-(reinterpret_cast<uintptr_t>(dst)&31u);
    _mm256_storeu_si256((__m256i*)dst,zero);
    _mm256_storeu_si256((__m256i*)(dst+size-32),zero);
    asm volatile("":::"memory");
#pragma clang loop unroll(full)
    for (int i=0;i<size-32-16;i+=32) {
        _mm256_store_si256((__m256i*)(dst+delta+i),zero);
        asm volatile("":::"memory");
    }
    _mm_store_si128((__m128i*)(dst+delta+size-48),_mm_setzero_si128());
}
constexpr Clear choices[]={stock,stock,clear16<false>,clear16<true>,aligned16,
                            clear32<false>,clear32<true>,aligned32};
Clear writer=stock;
}
extern "C" void *__wrap_memset(void *ptr,int val,size_t count) {
    if (val || count!=size) return __real_memset(ptr,val,count);
    writer((unsigned char*)ptr);
    return ptr;
}
extern "C" void select_clear(int k){ writer=choices[k]; }
extern "C" int check_clears(){
    int count=__builtin_cpu_supports("avx2")?8:5;
    alignas(64) std::array<unsigned char,size+256> data;
    for(int k=0;k<count;++k) for(int j=0;j<128;++j){
        data.fill(0xcc);
        choices[k](data.data()+64+j);
        for(unsigned i=0;i<data.size();++i)
            if(data[i]!=((i>=64+j && i<64+j+size)?0:0xcc)) return 0;
    }
    return count;
}
