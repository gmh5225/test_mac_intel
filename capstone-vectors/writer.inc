#ifdef X86_INTEL_BASE_DISPLACEMENT
/* A table register is at most seven bytes. The longest displacement is
 * " - 0x80000000". Reserve both brackets and the terminator up front. */
static bool printBaseDisplacement(SStream *stream, unsigned base, int64_t disp)
{
	if (!base || base >= X86_NUM_TARGET_REGS || disp < INT32_MIN ||
	    disp > INT32_MAX || stream->is_closed ||
	    (stream->markup_stream && stream->prefixed_by_markup) ||
	    stream->index > sizeof(stream->buffer) - (2 + 7 + 13 + 1) ||
	    cs_vsnprintf != cs_default_vsnprintf)
		return false;

	char *out = stream->buffer + stream->index;
	*out++ = '[';
	const unsigned length = getRegisterNameLength(base);
	memcpy(out, getRegisterName(base), length);
	out = X86_writeDisplacement(out + length, (int32_t)disp);
	*out++ = ']';
	*out = '\0';
	stream->index = (size_t)(out - stream->buffer);
	return true;
}
#endif
