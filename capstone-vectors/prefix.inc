/* Copy the ordinary mnemonic bytes and return the start of its operands.
 * Prefix markers and other bytes retain the general spelling. */
static inline size_t splitOperandBoundary(char *mnemonic, const char *text)
{
	size_t off = 0;
	unsigned byte = (unsigned char)text[0];
	while (off < CS_MNEMONIC_SIZE - 1 && byte - '!' < '|' - '!') {
		mnemonic[off++] = (char)byte;
		byte = (unsigned char)text[off];
	}
	while (byte && byte != ' ' && byte != '\t') {
		if (off < CS_MNEMONIC_SIZE - 1)
			mnemonic[off] = byte == '|' ? ' ' : (char)byte;
		byte = (unsigned char)text[++off];
	}
	while (byte == ' ' || byte == '\t')
		byte = (unsigned char)text[++off];
	return off;
}

