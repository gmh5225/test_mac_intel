#include "arch/X86/X86DisassemblerDecoder.h"
#include <string.h>

struct raw_result {
	InternalInstruction state;
	struct InstructionSpecifier selected;
	OperandSpecifier operands[X86_MAX_OPERANDS];
	unsigned have_spec, have_operands, same_code;
	int status;
};

size_t raw_size(void) { return sizeof(struct raw_result); }

void raw_result(void *out, const uint8_t *code, size_t len,
                unsigned mode, unsigned seed)
{
	struct raw_result *r = out;
	memset(r, 0, sizeof(*r));
	InternalInstruction *s = &r->state;
	s->hasAdSize = (seed & 1) != 0;
	s->hasOpSize = (seed & 2) != 0;
	r->status = decodeInstruction(s, code, len, (cs_mode)mode);
	r->same_code = s->code == code;
	if (s->spec) {
		r->have_spec = 1;
		r->selected = *s->spec;
	}
	if (s->operands) {
		r->have_operands = 1;
		memcpy(r->operands, s->operands, sizeof(r->operands));
	}
	s->spec = NULL;
	s->operands = NULL;
	s->code = NULL;
}

