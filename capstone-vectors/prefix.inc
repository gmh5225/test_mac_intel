/* The printer initialized these eight bytes. Keep ordinary mnemonic bytes;
 * the scalar loop handles the first separator, NUL or prefix marker. */
static inline unsigned copyMnemonicPrefix8(char *dest, const char *text)
{
	__m128i bytes = _mm_setzero_si128();
	memcpy(&bytes, text, 8);
	const __m128i separators = _mm_or_si128(
		_mm_or_si128(_mm_cmpeq_epi8(bytes, _mm_setzero_si128()),
			     _mm_cmpeq_epi8(bytes, _mm_set1_epi8(' '))),
		_mm_or_si128(_mm_cmpeq_epi8(bytes, _mm_set1_epi8('\t')),
			     _mm_cmpeq_epi8(bytes, _mm_set1_epi8('|'))));
	const unsigned count = (unsigned)__builtin_ctz(
		(unsigned)_mm_movemask_epi8(separators) | 0x100u);
	const __m128i positions = _mm_setr_epi8(0, 1, 2, 3, 4, 5, 6, 7,
						0, 0, 0, 0, 0, 0, 0, 0);
	const __m128i visible = _mm_and_si128(
		bytes, _mm_cmpgt_epi8(_mm_set1_epi8((char)count), positions));
	memcpy(dest, &visible, 8);
	return count;
}
