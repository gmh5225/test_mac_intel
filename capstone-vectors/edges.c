#define main capstone_existing_tests
#include "x86_simple_output.c"
#undef main
#define X86_ROUNDED_SCAN_IDS
#include "arch/X86/X86RoundedRegisterPlan.h"
#include <sys/mman.h>
#include <unistd.h>

static void encode(uint8_t *code, unsigned map, unsigned opcode, unsigned wpp,
                   unsigned rc, unsigned dst, unsigned src, unsigned rm)
{
    code[0] = 0x62;
    code[1] = map | ((dst & 8) ? 0 : 0x80) | ((rm & 16) ? 0 : 0x40) |
              ((rm & 8) ? 0 : 0x20) | ((dst & 16) ? 0 : 0x10);
    code[2] = ((wpp >> 2) << 7) | ((~src & 15) << 3) | 4 | (wpp & 3);
    code[3] = 0x10 | (rc << 5) | ((src & 16) ? 0 : 8);
    code[4] = opcode;
    code[5] = 0xc0 | ((dst & 7) << 3) | (rm & 7);
}

static unsigned long long checked;
static bool same(csh handles[2], uint8_t *end, const uint8_t *code, size_t size)
{
    uint8_t *bytes = end - size;
    memcpy(bytes, code, size);
    if (!compare_at(handles, bytes, size, checked & 255, UINT64_MAX - checked))
        return false;
    ++checked;
    return true;
}

int main(void)
{
    const size_t page = (size_t)sysconf(_SC_PAGESIZE);
    uint8_t *area = mmap(NULL, 2 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (area == MAP_FAILED || mprotect(area + page, page, PROT_NONE)) return 2;
    uint8_t *end = area + page;
    private_iter = X86_disasmIterText;
    csh h[2];
    if (cs_open(CS_ARCH_X86, CS_MODE_64, h) || cs_open(CS_ARCH_X86, CS_MODE_64, h + 1)) return 2;
    cs_opt_mnem other = { X86_INS_INT3, "different" };
    if (cs_option(h[1], CS_OPT_MNEMONIC, (size_t)&other)) return 2;
    for (unsigned opt = 0; opt < 6; ++opt) {
        for (unsigned i = 0; i < 2; ++i) {
            if (cs_option(h[i], CS_OPT_DETAIL, opt == 0 ? CS_OPT_OFF : opt == 2 ? (CS_OPT_ON | CS_OPT_DETAIL_REAL) : CS_OPT_ON) ||
                cs_option(h[i], CS_OPT_SYNTAX, opt == 3 ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL) ||
                cs_option(h[i], CS_OPT_UNSIGNED, opt == 4) || cs_option(h[i], CS_OPT_TEXT, opt != 5)) return 2;
        }
        uint8_t code[15] = {0};
        for (unsigned map = 1; map <= 3; ++map) for (unsigned op = 0; op < 256; ++op)
        for (unsigned wpp = 0; wpp < 8; ++wpp) {
            encode(code, map, op, wpp, 0, 0, 0, 0);
            if (!X86_roundedRegisterRow(code)) continue;
            for (unsigned rc = 0; rc < 4; ++rc) {
                for (unsigned i = 0; i < 32; ++i) for (unsigned j = 0; j < 32; ++j) {
                    unsigned k = (3 * i + j + op + rc) & 31;
                    encode(code, map, op, wpp, rc, i, j, k);
                    if (!same(h, end, code, 6)) return 3;
                }
                encode(code, map, op, wpp, rc, 9, 10, 31);
                for (unsigned cut = 0; cut < 6; ++cut) if (!same(h, end, code, cut)) return 3;
                if (!same(h, end, code, sizeof(code))) return 3;
                for (unsigned bit = 0; bit < 8; ++bit) {
                    code[3] ^= (uint8_t)(1u << bit);
                    if (!same(h, end, code, 6)) return 3;
                    code[3] ^= (uint8_t)(1u << bit);
                }
            }
        }
        /* Ordinary SSE register spellings use the same wide name-copy primitive. */
        for (unsigned op = 0; op < 256; ++op) for (unsigned rex = 0; rex < 16; ++rex) {
            for (unsigned mr = 0xc0; mr <= 0xff; ++mr) {
                uint8_t legacy[] = {(uint8_t)(0x40 | rex), 0x0f, (uint8_t)op, (uint8_t)mr, 0x5a};
                if (!same(h, end, legacy, sizeof(legacy))) return 3;
            }
        }
    }
    if (cs_close(h) || cs_close(h + 1) || munmap(area, 2 * page)) return 2;
    printf("%llu\n", checked);
    return 0;
}

