/* Loops over the public APIs of the C decoders. */
#include <stdint.h>
#include <string.h>
#include "counts.h"

static uint64_t text_sum(const char *s)
{
	size_t n = strlen(s);
	return n + (n ? (unsigned char)s[n - 1] : 0);
}

/* ------------------------------------------------------------------ fadec */
#include <fadec.h>
static void fadec_run(unsigned mode, unsigned bits, const uint8_t *bytes,
		      size_t len, unsigned repeats, struct counts *out)
{
	char text[128];
	for (unsigned r = 0; r < repeats; r++) {
		size_t at = 0;
		while (at < len) {
			FdInstr insn;
			int n = fd_decode(bytes + at, len - at, bits, 0, &insn);
			if (n < 0) {
				out->bad++;
				at++;
				continue;
			}
			out->ok++;
			out->sum += FD_TYPE(&insn);
			if (mode == OPERANDS || mode == DETAIL) {
				for (unsigned i = 0; i < 4; i++) {
					FdOpType t = FD_OP_TYPE(&insn, i);
					if (t == FD_OT_NONE)
						break;
					out->sum += t;
					if (t == FD_OT_REG)
						out->sum += FD_OP_REG(&insn, i);
					else if (t == FD_OT_MEM)
						out->sum += FD_OP_BASE(&insn, i) +
							    FD_OP_INDEX(&insn, i) +
							    FD_OP_SCALE(&insn, i) +
							    FD_OP_DISP(&insn, i);
					else
						out->sum += FD_OP_IMM(&insn, i);
				}
			}
			if (mode == FORMAT || mode == DETAIL) {
				fd_format_abs(&insn, 0x100000 + at, text,
					      sizeof(text));
				out->sum += text_sum(text);
			}
			at += n;
		}
	}
}

/* ----------------------------------------------------------------- disarm */
#include <disarm64.h>
static void disarm_run(unsigned mode, const uint8_t *bytes, size_t len,
		       unsigned repeats, struct counts *out)
{
	char text[128];
	for (unsigned r = 0; r < repeats; r++) {
		for (size_t at = 0; at + 4 <= len; at += 4) {
			uint32_t word;
			memcpy(&word, bytes + at, 4);
			if (mode == SCAN) {
				enum Da64InstKind k = da64_classify(word);
				if (k == DA64I_UNKNOWN)
					out->bad++;
				else
					out->ok++;
				out->sum += k;
				continue;
			}
			struct Da64Inst insn;
			da64_decode(word, &insn);
			if (insn.mnem == DA64I_UNKNOWN) {
				out->bad++;
				continue;
			}
			out->ok++;
			out->sum += insn.mnem;
			if (mode == OPERANDS || mode == DETAIL) {
				for (unsigned i = 0; i < 5; i++) {
					if (insn.ops[i].type == DA_OP_NONE)
						break;
					out->sum += insn.ops[i].type +
						    insn.ops[i].reg +
						    insn.ops[i].uimm16;
				}
				out->sum += insn.imm64;
			}
			if (mode == FORMAT || mode == DETAIL) {
				da64_format_abs(&insn, 0x100000 + at, text);
				out->sum += text_sum(text);
			}
		}
	}
}

/* ------------------------------------------------------------------ zydis */
#include <Zydis/Zydis.h>
static void zydis_run(unsigned mode, unsigned bits, const uint8_t *bytes,
		      size_t len, unsigned repeats, struct counts *out)
{
	ZydisDecoder decoder;
	ZydisFormatter formatter;
	char text[256];
	ZydisDecoderInit(&decoder,
			 bits == 64 ? ZYDIS_MACHINE_MODE_LONG_64 :
				      ZYDIS_MACHINE_MODE_LEGACY_32,
			 bits == 64 ? ZYDIS_STACK_WIDTH_64 :
				      ZYDIS_STACK_WIDTH_32);
	ZydisFormatterInit(&formatter, ZYDIS_FORMATTER_STYLE_INTEL);
	if (mode == SCAN)
		ZydisDecoderEnableMode(&decoder, ZYDIS_DECODER_MODE_MINIMAL,
				       ZYAN_TRUE);
	for (unsigned r = 0; r < repeats; r++) {
		size_t at = 0;
		while (at < len) {
			ZydisDecoderContext ctx;
			ZydisDecodedInstruction insn;
			ZydisDecodedOperand ops[ZYDIS_MAX_OPERAND_COUNT_VISIBLE];
			if (!ZYAN_SUCCESS(ZydisDecoderDecodeInstruction(
				    &decoder, &ctx, bytes + at, len - at,
				    &insn))) {
				out->bad++;
				at++;
				continue;
			}
			out->ok++;
			out->sum += mode == SCAN ? insn.opcode : insn.mnemonic;
			if (mode != SCAN)
				ZydisDecoderDecodeOperands(
					&decoder, &ctx, &insn, ops,
					insn.operand_count_visible);
			if (mode == OPERANDS || mode == DETAIL) {
				for (unsigned i = 0;
				     i < insn.operand_count_visible; i++) {
					const ZydisDecodedOperand *o = &ops[i];
					out->sum += o->type;
					if (o->type == ZYDIS_OPERAND_TYPE_REGISTER)
						out->sum += o->reg.value;
					else if (o->type ==
						 ZYDIS_OPERAND_TYPE_MEMORY)
						out->sum +=
							o->mem.base +
							o->mem.index +
							o->mem.scale +
							o->mem.disp.value;
					else if (o->type ==
						 ZYDIS_OPERAND_TYPE_IMMEDIATE)
						out->sum += o->imm.value.u;
				}
			}
			if (mode == FORMAT || mode == DETAIL) {
				ZydisFormatterFormatInstruction(
					&formatter, &insn, ops,
					insn.operand_count_visible, text,
					sizeof(text), 0x100000 + at, NULL);
				out->sum += text_sum(text);
			}
			at += insn.length;
		}
	}
}

/* --------------------------------------------------------------- bddisasm */
#include <bddisasm.h>
static void bdd_run(unsigned mode, unsigned bits, const uint8_t *bytes,
		    size_t len, unsigned repeats, struct counts *out)
{
	char text[ND_MIN_BUF_SIZE];
	uint8_t code = bits == 64 ? ND_CODE_64 : ND_CODE_32;
	uint8_t data = bits == 64 ? ND_DATA_64 : ND_DATA_32;
	for (unsigned r = 0; r < repeats; r++) {
		size_t at = 0;
		while (at < len) {
			if (mode == SCAN) {
				INSTRUX_MINI ix;
				if (!ND_SUCCESS(NdDecodeMini(&ix, bytes + at,
							     len - at, code))) {
					out->bad++;
					at++;
					continue;
				}
				out->ok++;
				out->sum += ix.Instruction;
				at += ix.Length;
				continue;
			}
			INSTRUX ix;
			if (!ND_SUCCESS(NdDecodeEx(&ix, bytes + at, len - at,
						   code, data))) {
				out->bad++;
				at++;
				continue;
			}
			out->ok++;
			out->sum += ix.Instruction;
			if (mode == OPERANDS || mode == DETAIL) {
				for (unsigned i = 0; i < ix.ExpOperandsCount;
				     i++) {
					const ND_OPERAND *o = &ix.Operands[i];
					out->sum += o->Type;
					if (o->Type == ND_OP_REG)
						out->sum += o->Info.Register.Reg;
					else if (o->Type == ND_OP_MEM)
						out->sum += o->Info.Memory.Base +
							    o->Info.Memory.Index +
							    o->Info.Memory.Scale +
							    o->Info.Memory.Disp;
					else if (o->Type == ND_OP_IMM)
						out->sum += o->Info.Immediate.Imm;
				}
			}
			if (mode == FORMAT || mode == DETAIL) {
				NdToText(&ix, 0x100000 + at, sizeof(text), text);
				out->sum += text_sum(text);
			}
			at += ix.Length;
		}
	}
}

/* --------------------------------------------------------------- diStorm3 */
#include <distorm.h>
#include <mnemonics.h>
static int distorm_run(unsigned mode, unsigned bits, const uint8_t *bytes,
		       size_t len, unsigned repeats, struct counts *out)
{
	static _DInst insns[1024];
	for (unsigned r = 0; r < repeats; r++) {
		_CodeInfo ci = { .codeOffset = 0,
				 .code = bytes,
				 .codeLen = (int)len,
				 .dt = bits == 64 ? Decode64Bits : Decode32Bits,
				 .features = 0 };
		for (;;) {
			unsigned used = 0;
			_DecodeResult res = distorm_decompose64(
				&ci, insns, 1024, &used);
			for (unsigned i = 0; i < used; i++) {
				if (insns[i].flags == FLAG_NOT_DECODABLE) {
					out->bad++;
					continue;
				}
				out->ok++;
				out->sum += insns[i].opcode;
				if (mode == OPERANDS || mode == DETAIL)
					for (unsigned k = 0; k < insns[i].opsNo;
					     k++)
						out->sum +=
							insns[i].ops[k].type +
							insns[i].ops[k].index;
				if (mode == FORMAT || mode == DETAIL) {
					_DecodedInst f;
					distorm_format64(&ci, insns + i, &f);
					out->sum += text_sum(
							    (char *)f.mnemonic.p) +
						    text_sum((char *)f.operands.p);
				}
			}
			if (res == DECRES_SUCCESS)
				break;
			if (res != DECRES_MEMORYERR)
				return 1;
			size_t step = insns[used - 1].addr +
				      insns[used - 1].size - ci.codeOffset;
			ci.code += step;
			ci.codeLen -= (int)step;
			ci.codeOffset += step;
		}
	}
	return 0;
}

#ifdef HAVE_XED
#include <xed/xed-interface.h>
static void xed_run(unsigned mode, unsigned bits, const uint8_t *bytes,
		    size_t len, unsigned repeats, struct counts *out)
{
	static int ready;
	char text[256];
	xed_state_t st;
	if (!ready) {
		xed_tables_init();
		ready = 1;
	}
	xed_state_zero(&st);
	xed_state_init2(&st,
			bits == 64 ? XED_MACHINE_MODE_LONG_64 :
				     XED_MACHINE_MODE_LEGACY_32,
			bits == 64 ? XED_ADDRESS_WIDTH_64b :
				     XED_ADDRESS_WIDTH_32b);
	for (unsigned r = 0; r < repeats; r++) {
		size_t at = 0;
		while (at < len) {
			xed_decoded_inst_t x;
			xed_decoded_inst_zero_set_mode(&x, &st);
			size_t left = len - at > 15 ? 15 : len - at;
			if (xed_decode(&x, bytes + at, (unsigned)left) !=
			    XED_ERROR_NONE) {
				out->bad++;
				at++;
				continue;
			}
			out->ok++;
			out->sum += xed_decoded_inst_get_iclass(&x);
			if (mode == OPERANDS || mode == DETAIL) {
				const xed_inst_t *xi = xed_decoded_inst_inst(&x);
				for (unsigned i = 0; i < xed_inst_noperands(xi);
				     i++) {
					const xed_operand_t *o =
						xed_inst_operand(xi, i);
					xed_operand_enum_t n =
						xed_operand_name(o);
					out->sum += n;
					if (xed_operand_is_register(n))
						out->sum +=
							xed_decoded_inst_get_reg(
								&x, n);
				}
				if (xed_decoded_inst_number_of_memory_operands(
					    &x))
					out->sum +=
						xed_decoded_inst_get_base_reg(
							&x, 0) +
						xed_decoded_inst_get_index_reg(
							&x, 0) +
						xed_decoded_inst_get_memory_displacement(
							&x, 0);
			}
			if (mode == FORMAT || mode == DETAIL) {
				xed_format_context(XED_SYNTAX_INTEL, &x, text,
						   sizeof(text), 0x100000 + at,
						   NULL, NULL);
				out->sum += text_sum(text);
			}
			at += xed_decoded_inst_get_length(&x);
		}
	}
}
#endif

int c_run(const char *lib, const char *arch, unsigned mode,
	  const uint8_t *bytes, size_t len, unsigned repeats,
	  struct counts *out)
{
	unsigned bits = !strcmp(arch, "x64") ? 64 : !strcmp(arch, "x32") ? 32 : 0;
	if (!strcmp(lib, "disarm") && !strcmp(arch, "a64"))
		return disarm_run(mode, bytes, len, repeats, out), 0;
	if (!bits)
		return 1;
	if (!strcmp(lib, "fadec"))
		return fadec_run(mode, bits, bytes, len, repeats, out), 0;
	if (!strcmp(lib, "zydis"))
		return zydis_run(mode, bits, bytes, len, repeats, out), 0;
	if (!strcmp(lib, "bddisasm"))
		return bdd_run(mode, bits, bytes, len, repeats, out), 0;
	if (!strcmp(lib, "distorm"))
		return distorm_run(mode, bits, bytes, len, repeats, out);
#ifdef HAVE_XED
	if (!strcmp(lib, "xed"))
		return xed_run(mode, bits, bytes, len, repeats, out), 0;
#endif
	return 1;
}
