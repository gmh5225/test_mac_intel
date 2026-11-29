#include "cs_disasm_array.h"

/* A non-x86 handle cannot enter the compact x86 scanner. The full decoder
 * reads current requested detail and text after any allocation callbacks. */
static bool read_foreign(cs_struct *handle, const uint8_t *code, size_t size,
                         cs_insn *insn, uint16_t *length)
{
    return cs_decode_full_insn(handle, code, size, insn, length, true);
}
size_t full_foreign_array(csh h, const uint8_t *p, size_t n, uint64_t ip,
                          size_t limit, cs_insn **out)
{
    return cs_disasm_array(h, p, n, ip, limit, out, read_foreign);
}
