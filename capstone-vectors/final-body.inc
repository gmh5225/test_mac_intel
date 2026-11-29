size_t CAPSTONE_API cs_disasm(csh ud, const uint8_t *buffer, size_t size,
			      uint64_t offset, size_t count, cs_insn **insn)
{
	struct cs_struct *handle;
	uint16_t insn_size;
	size_t c = 0, i;
	unsigned int f = 0; // index of the next instruction in the cache
	cs_insn *insn_cache; // cache contains disassembled instructions
	void *total = NULL;
	size_t total_size =
		0; // total size of output buffer containing all insns
	bool r;
	void *tmp;
	size_t skipdata_bytes;
	uint64_t offset_org; // save all the original info of the buffer
	size_t size_org;
	const uint8_t *buffer_org;
	unsigned int cache_size = INSN_CACHE_SIZE;
	size_t next_offset;

	handle = (struct cs_struct *)(uintptr_t)ud;
	if (!handle) {
		// FIXME: how to handle this case:
		// handle->errnum = CS_ERR_HANDLE;
		return 0;
	}

	handle->errnum = CS_ERR_OK;

#ifdef CAPSTONE_USE_SYS_DYN_MEM
	if (count > 0 && count <= INSN_CACHE_SIZE)
		cache_size = (unsigned int)count;
#endif

	// save the original offset for SKIPDATA
	buffer_org = buffer;
	offset_org = offset;
	size_org = size;

	total_size = sizeof(cs_insn) * cache_size;
	total = cs_mem_calloc(sizeof(cs_insn), cache_size);
	if (total == NULL) {
		// insufficient memory
		handle->errnum = CS_ERR_MEM;
		return 0;
	}

	insn_cache = total;

	while (size > 0) {
		/* Preserve this selection across detail-allocation callbacks. */
		const bool scan = use_x86_scan(handle);

		if (handle->detail_opt) {
			// allocate memory for @detail pointer
			insn_cache->detail =
				cs_mem_calloc(1, sizeof(cs_detail));
			if (!insn_cache->detail) {
				insn_cache = (cs_insn *)total;
				for (i = 0; i < c; i++, insn_cache++)
					cs_mem_free(insn_cache->detail);

				cs_mem_free(total);
				*insn = NULL;

				handle->errnum = CS_ERR_MEM;
				return 0;
			}
		} else {
			insn_cache->detail = NULL;
		}

		// save all the information for non-detailed mode
		insn_cache->address = offset;
#ifdef CAPSTONE_DIET
		// zero out mnemonic & op_str
		insn_cache->mnemonic[0] = '\0';
		insn_cache->op_str[0] = '\0';
#endif

#ifdef CAPSTONE_X86_BATCH_OUTPUT
		/* A detail allocator can switch options after it supplies the
		 * slot. The full decoder owns that transition. */
		if (!scan && !handle->no_text &&
		    (!insn_cache->detail || handle->detail_opt) &&
		    X86_tryBatchOutput(handle, buffer, size, insn_cache,
				       &insn_size))
			r = true;
		else
#endif
			r = decode_insn(handle, buffer, size, insn_cache,
					&insn_size, scan, true);
		if (CS_DECODE_LIKELY(r)) {
			next_offset = insn_size;
		} else {
			// encounter a broken instruction

			// free memory of @detail pointer
			if (handle->detail_opt) {
				cs_mem_free(insn_cache->detail);
			}

			// if there is no request to skip data, or remaining data is too small,
			// then bail out
			if (!handle->skipdata || handle->skipdata_size > size)
				break;

			if (handle->skipdata_setup.callback) {
				skipdata_bytes = handle->skipdata_setup.callback(
					buffer_org, size_org,
					(size_t)(offset - offset_org),
					handle->skipdata_setup.user_data);
				if (skipdata_bytes > size)
					// remaining data is not enough
					break;

				if (!skipdata_bytes)
					// user requested not to skip data, so bail out
					break;
			} else
				skipdata_bytes = handle->skipdata_size;

			// we have to skip some amount of data, depending on arch & mode
			// invalid ID for this "data" instruction
			insn_cache->id = 0;
			insn_cache->address = offset;
			insn_cache->size = (uint16_t)MIN(
				skipdata_bytes, sizeof(insn_cache->bytes));
			memcpy(insn_cache->bytes, buffer,
			       MIN(skipdata_bytes, sizeof(insn_cache->bytes)));
#ifdef CAPSTONE_DIET
			insn_cache->mnemonic[0] = '\0';
			insn_cache->op_str[0] = '\0';
#else
			strncpy(insn_cache->mnemonic,
				handle->skipdata_setup.mnemonic,
				sizeof(insn_cache->mnemonic) - 1);
			cs_skipdata_opstr(insn_cache->op_str, buffer,
					  skipdata_bytes);
#endif
			insn_cache->detail = NULL;

			next_offset = skipdata_bytes;
		}

		// one more instruction entering the cache
		f++;

		// one more instruction disassembled
		c++;
		if (count > 0 && c == count)
			// already got requested number of instructions
			break;

		if (f == cache_size) {
			/* The last record already occupies the final slot. */
			if (next_offset == size)
				break;
			// full cache, so expand the cache to contain incoming insns
			cache_size = cache_size * 8 / 5; // * 1.6 ~ golden ratio
			size_t old_total_size = total_size;
			total_size += (sizeof(cs_insn) * cache_size);
			tmp = cs_mem_realloc(total, total_size);
			if (tmp == NULL) { // insufficient memory
				if (handle->detail_opt) {
					insn_cache = (cs_insn *)total;
					for (i = 0; i < c; i++, insn_cache++)
						cs_mem_free(insn_cache->detail);
				}

				cs_mem_free(total);
				*insn = NULL;
				handle->errnum = CS_ERR_MEM;
				return 0;
			}
			// Zero reallocated memory to prevent
			// access to uninitialized memory down the line.
			memset(((uint8_t *)tmp) + old_total_size, 0,
			       total_size - old_total_size);

			total = tmp;
			// continue to fill in the cache after the last instruction
			insn_cache = (cs_insn *)((char *)total +
						 sizeof(cs_insn) * c);

			// reset f back to 0, so we fill in the cache from beginning
			f = 0;
		} else
			insn_cache++;

		buffer += next_offset;
		size -= next_offset;
		offset += next_offset;
	}

	if (!c) {
		// we did not disassemble any instruction
		cs_mem_free(total);
		total = NULL;
	} else if (f != cache_size) {
		// total did not fully use the last cache, so downsize it
		tmp = cs_mem_realloc(total,
				     total_size - (cache_size - f) *
							  sizeof(*insn_cache));
		if (tmp == NULL) { // insufficient memory
			// free all detail pointers
			if (handle->detail_opt) {
				insn_cache = (cs_insn *)total;
				for (i = 0; i < c; i++, insn_cache++)
					cs_mem_free(insn_cache->detail);
			}

			cs_mem_free(total);
			*insn = NULL;

			handle->errnum = CS_ERR_MEM;
			return 0;
		}

		total = tmp;
	}

	*insn = total;

	return c;
}
