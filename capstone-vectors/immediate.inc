typedef enum {
	ATTImmediateDecimal,
	ATTImmediateNegativeDecimal,
	ATTImmediateHex,
	ATTImmediateNegativeHex,
	ATTImmediateNarrowHex,
} ATTImmediateFormat;

#if defined(__GNUC__) && defined(__ELF__)
__attribute__((noinline, section(".cs_x86_att_immediate_text")))
#endif
static void printImmediateMagnitude(SStream *stream, ATTImmediateFormat format,
				    uint64_t magnitude)
{
	static const char *const formats[] = {
		"$%" PRIu64, "$-%" PRIu64, "$0x%" PRIx64, "$-0x%" PRIx64, "$0x%x",
	};
#if defined(CAPSTONE_USE_SYS_DYN_MEM) && !defined(CAPSTONE_HAS_OSXKERNEL) && \
	!defined(_KERNEL_MODE) && !defined(_WIN32_WCE) && !defined(CAPSTONE_DIET)
	if (cs_vsnprintf == cs_default_vsnprintf && !stream->is_closed &&
	    !(stream->markup_stream && stream->prefixed_by_markup) &&
	    stream->index <= sizeof(stream->buffer) - sizeof("$-18446744073709551615")) {
		stream->buffer[stream->index++] = '$';
		if (format == ATTImmediateDecimal || format == ATTImmediateNegativeDecimal) {
			if (magnitude <= 9) {
				if (format == ATTImmediateNegativeDecimal)
					stream->buffer[stream->index++] = '-';
				stream->buffer[stream->index++] = (char)('0' + magnitude);
				stream->buffer[stream->index] = '\0';
			} else {
				SStream_concat_dec64(stream, magnitude,
						     format == ATTImmediateNegativeDecimal);
			}
		} else {
			SStream_concat_hex64(stream, magnitude, format == ATTImmediateNegativeHex);
		}
		return;
	}
#endif
	/* CS_OPT_MEM receives the original format and its exact promoted type. */
	if (format == ATTImmediateNarrowHex)
		SStream_concat(stream, formats[format], (unsigned int)magnitude);
	else
		SStream_concat(stream, formats[format], magnitude);
}

