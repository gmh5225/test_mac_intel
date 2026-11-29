static inline void original_fill(struct cs_struct *handle, cs_insn *insn,
			     SStream *OS, MCInst *mci,
			     PostPrinter_t postprinter, const uint8_t *code,
			     bool stream_length_valid)
{
	SStream_trimls(OS);
	// Copy only decoded instruction bytes before the postprinter observes them.
	uint16_t copy_size = copy_insn_bytes(insn, code, false);
	insn->op_str[0] = '\0';
	insn->size = copy_size;

	// alias instruction might have ID saved in OpcodePub
	if (MCInst_getOpcodePub(mci))
		insn->id = MCInst_getOpcodePub(mci);

	// post printer handles some corner cases (hacky)
	if (postprinter)
		postprinter((csh)handle, insn, OS, mci);

#ifndef CAPSTONE_DIET
	memset(insn->mnemonic, '\0', sizeof(insn->mnemonic));
	memset(insn->op_str, '\0', sizeof(insn->op_str));
	size_t off = 0;
	while (off < sizeof(insn->mnemonic) - 1 && OS->buffer[off] &&
	       OS->buffer[off] != ' ' && OS->buffer[off] != '\t') {
		char c = OS->buffer[off];
		insn->mnemonic[off] = c == '|' ? ' ' : c;
		off++;
	}
	while (OS->buffer[off] && OS->buffer[off] != ' ' &&
	       OS->buffer[off] != '\t')
		off++;
	while (OS->buffer[off] == ' ' || OS->buffer[off] == '\t')
		off++;
	const char *operands = OS->buffer + off;
	if (stream_length_valid) {
#ifdef CS_MIPS_VISIBLE_OPERANDS
		/* MIPS can remove the MIPS16 comment or a '$' after printing.
		 * Both edits shorten the visible string without moving the cursor. */
		const size_t extent = strlen(operands);
#else
		const size_t extent = OS->index - off;
#endif
		const size_t length = MIN(extent, sizeof(insn->op_str) - 1);
		if (length > 32) {
			memcpy(insn->op_str, operands, length);
		} else if (length >= 16) {
			memcpy(insn->op_str, operands, 16);
			memcpy(insn->op_str + length - 16,
			       operands + length - 16, 16);
		} else if (length >= 8) {
			memcpy(insn->op_str, operands, 8);
			memcpy(insn->op_str + length - 8, operands + length - 8,
			       8);
		} else if (length >= 4) {
			memcpy(insn->op_str, operands, 4);
			memcpy(insn->op_str + length - 4, operands + length - 4,
			       4);
		} else if (length >= 2) {
			memcpy(insn->op_str, operands, 2);
			memcpy(insn->op_str + length - 2, operands + length - 2,
			       2);
		} else if (length) {
			insn->op_str[0] = operands[0];
		}
	} else {
		for (off = 0; operands[off] && off < sizeof(insn->op_str) - 1;
		     off++)
			insn->op_str[off] = operands[off];
	}

	// we might have customized mnemonic
	if (handle->mnem_list) {
		struct insn_mnem *tmp = handle->mnem_list;
		while (tmp) {
			if (tmp->insn.id == insn->id) {
				char str[CS_MNEMONIC_SIZE] = { 0 };

				if (!str_replace(str, insn->mnemonic,
						 cs_insn_name((csh)handle,
							      insn->id),
						 tmp->insn.mnemonic)) {
					// copy result to mnemonic
					CS_ASSERT_RET(sizeof(insn->mnemonic) ==
						      sizeof(str));
					(void)memcpy(insn->mnemonic, str,
						     sizeof(insn->mnemonic));
					insn->mnemonic[sizeof(insn->mnemonic) -
						       1] = '\0';
				}

				break;
			}
			tmp = tmp->next;
		}
	}
#endif
}
