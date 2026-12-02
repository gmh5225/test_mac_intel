#include <capstone/capstone.h>
extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
bool measure_fixed_iterator(csh handle, const uint8_t **p, size_t *size, uint64_t *address, cs_insn *insn)
{
	return X86_disasmIterText(handle, p, size, address, insn);
}

extern bool X86_disasmIter32(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
bool measure_fixed32(csh handle, const uint8_t **p, size_t *size, uint64_t *address, cs_insn *insn)
{
	return X86_disasmIter32(handle, p, size, address, insn);
}

#include "arch/X86/X86FeatureExtension.h"
bool measure_feature_entry(MCInst *instr, SStream *stream, bool att)
{
#ifdef X86_FEATURE_PRINTER_ENTRY
    return X86_tryPrintFeatureExtension(instr, stream, att);
#else
    return X86_printFeatureExtension(instr, stream, att);
#endif
}
