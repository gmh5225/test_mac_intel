#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MCInst.h"
#include "arch/X86/X86DisassemblerDecoder.h"

typedef bool projector(MCInst *, InternalInstruction *, OperandType);
extern projector proj_base_emit, proj_base_validate, proj_lane_emit, proj_lane_validate,
		 proj_word_emit, proj_word_validate;
static projector *emit = proj_base_emit;
static projector *validate = proj_base_validate;
#ifdef TRACE_PROJECTIONS
static unsigned long long emitted, validated;
__attribute__((destructor)) static void counts(void)
{
	fprintf(stderr, "address-translations %llu %llu\n", emitted, validated);
}
#endif

__attribute__((constructor)) static void select_projection(void)
{
	const char *s = getenv("STUDY_ADDRESS_PROJECTOR");
	if (s && !strcmp(s, "lane")) {
		emit = proj_lane_emit;
		validate = proj_lane_validate;
	} else if (s && !strcmp(s, "word")) {
		emit = proj_word_emit;
		validate = proj_word_validate;
	} else if (s && strcmp(s, "base")) {
		abort();
	}
}

bool selected_address_emit(MCInst *mi, InternalInstruction *raw, OperandType type)
{
#ifdef TRACE_PROJECTIONS
	++emitted;
#endif
	return emit(mi, raw, type);
}

bool selected_address_validate(MCInst *mi, InternalInstruction *raw, OperandType type)
{
#ifdef TRACE_PROJECTIONS
	++validated;
#endif
	return validate(mi, raw, type);
}

