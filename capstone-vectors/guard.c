#include <capstone/capstone.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

typedef bool (*Writer)(const uint8_t *, size_t, cs_insn *, uint16_t *);
extern bool baseline(const uint8_t *, size_t, cs_insn *, uint16_t *);
extern bool candidate(const uint8_t *, size_t, cs_insn *, uint16_t *);

struct Output { uint64_t left[2]; cs_insn instruction; uint64_t right[2]; };
struct Detail { uint64_t left[2]; cs_detail value; uint64_t right[2]; };
static unsigned long checks, hits, rejected;
static int compare(const uint8_t *code, size_t size, unsigned detail)
{
    struct Output out[2];
    struct Detail state[2];
    memset(out, checks & 1 ? 0xa5 : 0x5a, sizeof(out));
    memset(state, checks & 1 ? 0x5a : 0xa5, sizeof(state));
    bool ok[2];
    uint16_t lengths[] = { UINT16_MAX, UINT16_MAX };
    Writer writers[] = {baseline, candidate};
    for (unsigned n = 0; n < 2; ++n) {
        cs_detail *p = detail ? &state[n].value : NULL;
        out[n].instruction.detail = p;
        ok[n] = writers[n](code, size, &out[n].instruction, &lengths[n]);
        if (out[n].instruction.detail != p) return 1;
        out[n].instruction.detail = NULL;
    }
    if (ok[0] != ok[1] || lengths[0] != lengths[1] ||
        memcmp(out, out + 1, sizeof(out[0])) || memcmp(state, state + 1, sizeof(state[0]))) return 2;
    ++checks;
    if (ok[0]) ++hits; else ++rejected;
    return 0;
}
int main(void)
{
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    uint8_t *p = mmap(NULL, page * 3, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (p == MAP_FAILED || mprotect(p + page, page, PROT_READ | PROT_WRITE)) return 5;
    const uint8_t opcodes[] = {0xdb,0xd4,0xfb,0x28,0x59,0xb4,0xb5,0x10,0x7e,0xff};
    const int32_t disps[] = {0,1,-1,9,-10,16,127,-128,128,-129,4095,INT32_MIN,INT32_MAX};
    for (unsigned layout=0; layout<2; ++layout) {
        unsigned limit=layout ? sizeof(opcodes) : 256;
        for (unsigned op=0; op<limit; ++op)
        for (unsigned map=1; map<=3; ++map)
        for (unsigned n=0; n<(layout ? 1024u : 64u); ++n) {
            uint8_t mod = (n >> 4) & 3, rm = (n >> 6) & 7;
            if (!layout) rm = (n + op) & 7;
            uint8_t dst=(n+op) & 15, src=((n >> 4)+op) & 15;
            unsigned ll=(n ^ op) & 1, w=((n >> 1) ^ op) & 1;
            if (layout && (opcodes[op]==0xb4 || opcodes[op]==0xb5)) w=1;
            uint8_t bytes[9] = {0xc4, (uint8_t)(map | (dst<8?128:0) | ((~n)&96)),
                        (uint8_t)((w<<7) | ((15-src)<<3) | (ll<<2) | (layout?1:((n>>2)&3))),
                        layout ? opcodes[op] : (uint8_t)op, (uint8_t)((mod<<6)|((dst&7)<<3)|rm)};
            int32_t displacement=disps[(n+op)% (sizeof(disps)/sizeof(disps[0]))];
            for (unsigned i=0; i<4; ++i) bytes[5+i]=(uint8_t)((uint32_t)displacement>>(8*i));
            unsigned need=5+((mod==2 || (!mod && rm==5)) ? 4 : (mod==1));
            for (unsigned sample=0; sample<2; ++sample) {
                unsigned size=sample ? need : (n+op)%(need+1);
                uint8_t *code=(n&1) ? p+page : p+2*page-size;
                memcpy(code,bytes,size);
                for (unsigned detail=0; detail<2; ++detail)
                    if (compare(code,size,detail)) {
                        fprintf(stderr,"Mismatch at map %u op %x flags %x ModRM %x size %u detail %u\n",map,bytes[3],bytes[2],bytes[4],size,detail);
                        return 1;
                    }
            }
        }
    }
    if (munmap(p,3*page) || !hits || !rejected) return 6;
    printf("%lu %lu %lu\n",checks,hits,rejected);
    return 0;
}

