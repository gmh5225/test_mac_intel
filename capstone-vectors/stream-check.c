#include "cs.c"
#include "original-fill.h"

static SStream observed[2];
static cs_insn visible[2];
static unsigned phase, action;

static void observe(csh handle, cs_insn *insn, SStream *stream, MCInst *mci)
{
	(void)handle;
	(void)mci;
	memcpy(&observed[phase], stream, sizeof(*stream));
	memcpy(&visible[phase], insn, sizeof(*insn));
	if (action == 2) {
		memcpy(stream->buffer, "test|detail\t operand", 21);
		stream->index = 20;
		insn->alias_id = 77;
	} else if (action == 3) {
		stream->buffer[0] = '\0';
		stream->index = 0;
	}
}

int main(void)
{
	cs_struct h = { 0 };
	h.arch = CS_ARCH_X86;
	const uint8_t code[16] = { 0x48, 0x01, 0xd8 };
	const unsigned offsets[] = { 0, 1, 2, 5, 7, 15, 31, 63 };
	const unsigned lengths[] = { 0, 1, 2, 3, 7, 8, 15, 16, 30, 31, 32, 33, 55 };
	const unsigned operands[] = { 0, 1, 2, 3, 4, 7, 8, 15, 16, 31, 32, 33, 158, 160, 200 };
	uint64_t cases = 0;
	for (unsigned l = 0; l < ARR_SIZE(offsets); ++l)
	for (unsigned n = 0; n < ARR_SIZE(lengths); ++n)
	for (unsigned k = 0; k < ARR_SIZE(operands); ++k)
	for (unsigned sep = 0; sep < 4; ++sep)
	for (unsigned bars = 0; bars < 3; ++bars)
	for (action = 0; action <= 3; ++action)
	for (unsigned cur = 0; cur < 4; ++cur) {
		SStream src, copy[2];
		memset(&src, 0x79, sizeof(src));
		src.is_closed = src.markup_stream = src.unsigned_num = false;
		src.prefixed_by_markup = false;
		size_t i = 0;
		for (unsigned j = 0; j < offsets[l]; ++j) src.buffer[i++] = j & 1 ? ' ' : '\t';
		for (unsigned j = 0; j < lengths[n]; ++j)
			src.buffer[i++] = bars && j % (bars==1 ? 3 : 7) == 0 ? '|' : (char)('a' + j % 26);
		for (unsigned j = 0; j < sep; ++j) src.buffer[i++] = j & 1 ? ' ' : '\t';
		for (unsigned j = 0; j < operands[k] && i + 1 < sizeof(src.buffer); ++j) src.buffer[i++] = j % 13 ? 'r' : '|';
		src.buffer[i] = 0;
		src.index = cur == 0 ? i : cur == 1 ? 0 : cur == 2 ? i / 2 : SIZE_MAX;
		cs_insn baseline = { 0 }, candidate;
		baseline.id = X86_INS_ADD;baseline.address = 0x1000;baseline.size = 3;
		memset(baseline.bytes, 0x5a, sizeof(baseline.bytes));
		memset(baseline.op_str, 0x5a, sizeof(baseline.op_str));
		memset(baseline.mnemonic, 0xa5, sizeof(baseline.mnemonic));
		memcpy(&candidate, &baseline, sizeof(candidate));
		memcpy(&copy[0], &src, sizeof(src));memcpy(&copy[1], &src, sizeof(src));
		MCInst m = { 0 };m.csh = &h;
		const bool trusted = cur == 0 && action <= 1;
		phase = 0; original_fill(&h, &baseline, &copy[0], &m, action ? observe : NULL, code, trusted);
		phase = 1; fill_insn(&h, &candidate, &copy[1], &m, action ? observe : NULL, code, trusted);
		if (memcmp(&baseline, &candidate, sizeof(candidate)) ||
		    (action && (memcmp(observed, observed + 1, sizeof(src)) ||
				memcmp(visible, visible + 1, sizeof(candidate)) ||
				memcmp(copy, copy + 1, sizeof(src))))) {
			fprintf(stderr, "case %u %u %u %u %u %u %u\n", l,n,k,sep,bars,action,cur);return 2;
		}
		++cases;
	}
	/* Start visible operands next to the physical end of the stream. All
	 * bytes outside the decoded record and all fields seen by the callback
	 * remain observable. A stale cursor cannot bound the copy. */
	for (unsigned trailing = 0; trailing <= sizeof(((cs_insn *)0)->op_str) + 1; ++trailing)
	for (action = 0; action <= 3; ++action)
	for (unsigned cursor = 0; cursor < 3; ++cursor) {
		SStream src, copy[2];
		memset(&src, 0x79, sizeof(src));
		src.is_closed = src.markup_stream = src.unsigned_num = false;
		src.prefixed_by_markup = false;
		const size_t last = sizeof(src.buffer) - 1;
		memset(src.buffer, 'm', last - trailing - 1);
		src.buffer[last - trailing - 1] = '\t';
		memset(src.buffer + last - trailing, 'r', trailing);
		src.buffer[last] = 0;
		src.index = cursor == 0 ? last : cursor == 1 ? 1 : SIZE_MAX;
		cs_insn insn[2]; memset(insn, 0x5a, sizeof(insn));
		insn[0].size = insn[1].size = 3;
		insn[0].detail = insn[1].detail = NULL;
		MCInst m = { 0 };m.csh = &h;
		memcpy(copy, &src, sizeof(src));memcpy(copy + 1, &src, sizeof(src));
		const bool trusted = !cursor && action <= 1;
		phase=0;original_fill(&h, insn, copy, &m, action ? observe : NULL, code, trusted);
		phase=1;fill_insn(&h, insn + 1, copy + 1, &m, action ? observe : NULL, code, trusted);
		if (memcmp(insn, insn + 1, sizeof(*insn)) || memcmp(copy, copy + 1, sizeof(src)) ||
		    (action && (memcmp(observed, observed + 1, sizeof(src)) ||
				memcmp(visible, visible + 1, sizeof(*insn)))))return 3;
		++cases;
	}
	printf("%llu\n", (unsigned long long)cases);
	return 0;
}

