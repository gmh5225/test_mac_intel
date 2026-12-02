static void printHexImmediate(SStream *stream, uint64_t value, bool narrow)
{
#if !defined(CAPSTONE_DIET) && defined(CAPSTONE_USE_SYS_DYN_MEM) && \
	!defined(CAPSTONE_HAS_OSXKERNEL) && !defined(_KERNEL_MODE) && \
	!defined(_WIN32_WCE)
	if (cs_vsnprintf == cs_default_vsnprintf && !stream->is_closed &&
	    !(stream->markup_stream && stream->prefixed_by_markup) &&
	    stream->index <= sizeof(stream->buffer) - sizeof("$0xffffffffffffffff")) {
		stream->buffer[stream->index++] = '$';
		SStream_concat_hex64(stream, value, false);
		return;
	}
#endif
	if (narrow)
		SStream_concat(stream, "$0x%x", (unsigned int)value);
	else
		SStream_concat(stream, "$0x%" PRIx64, value);
}
