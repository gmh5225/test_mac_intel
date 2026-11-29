#include "arch/X86/X86ScanAdapter.h"
extern bool X86_disasmIter32(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
bool measure_fixed_iterator(csh h, const uint8_t **p, size_t *n, uint64_t *a, cs_insn *i)
{
	return X86_disasmIterText(h, p, n, a, i);
}
bool measure_fixed32(csh h, const uint8_t **p, size_t *n, uint64_t *a, cs_insn *i)
{
	return X86_disasmIter32(h, p, n, a, i);
}
X86ScanBatchResult measure_scan_batch(unsigned native, csh h, const uint8_t *p, size_t n,
				      uint64_t a, uint32_t *out, size_t count)
{
	return native ? X86_scanNativeBatch(h, p, n, a, out, count) :
			X86_scanBatch(h, p, n, a, out, count);
}
static uint64_t hits;
uint64_t measure_vex2_hits(void) { return hits; }
#ifdef COUNT_C5
extern uint32_t __real_X86_scanVex2Word(const uint8_t *, size_t);
uint32_t __wrap_X86_scanVex2Word(const uint8_t *p, size_t n)
{
	uint32_t word = __real_X86_scanVex2Word(p, n);
	hits += word != 0;
	return word;
}
#endif
