#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <dlfcn.h>
#include <limits>
#include <new>
#include <sys/mman.h>
#include <unistd.h>

extern "C" {
#include "SStream.h"
}

int main(int argc, char **argv)
{
	if (argc != 3)
		return 2;
	using Trim = void (*)(SStream *);
	const auto page_size = static_cast<size_t>(sysconf(_SC_PAGESIZE));
	const size_t map_size = 4 * page_size;
	auto *pages = static_cast<char *>(mmap(nullptr, map_size,
		PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
	if (pages == MAP_FAILED || sizeof(SStream) >= page_size ||
	    mprotect(pages + page_size, page_size, PROT_NONE) ||
	    mprotect(pages + 3 * page_size, page_size, PROT_NONE))
		return 2;
	auto *base = new (pages + page_size - sizeof(SStream)) SStream;
	auto *entry = new (pages + 3 * page_size - sizeof(SStream)) SStream;
	void *left = dlopen(argv[1], RTLD_LOCAL | RTLD_NOW);
	void *right = dlopen(argv[2], RTLD_LOCAL | RTLD_NOW);
	if (!left || !right)
		return 2;
	Trim orig = reinterpret_cast<Trim>(dlsym(left, "cs_probe_trim"));
	Trim next = reinterpret_cast<Trim>(dlsym(right, "cs_probe_trim"));
	if (!orig || !next)
		return 2;
	unsigned long samples = 0;
	for (size_t extent = 0; extent < SSTREAM_BUF_LEN; ++extent) {
		for (size_t indent = 0; indent <= extent; ++indent) {
			const std::array<size_t, 10> cursors = {
				0, 1, indent ? indent - 1 : 0, indent,
				std::min(indent + 1, extent), extent ? extent - 1 : 0,
				extent, extent + 1, SSTREAM_BUF_LEN + 7,
				std::numeric_limits<size_t>::max()
			};
			for (size_t cursor : cursors) {
				// Preserve invisible bytes beyond the first NUL and
				// the original formatter flags on both streams.
				std::memset(base, 0, sizeof(*base));
				std::fill(base->buffer, base->buffer + SSTREAM_BUF_LEN, 'Z');
				for (size_t pos = 0; pos < indent; ++pos)
					base->buffer[pos] = (pos & 1) ? '\t' : ' ';
				if (indent < extent)
					base->buffer[indent] = (extent & 1) ? 'A' : '|';
				base->buffer[extent] = '\0';
				base->index = cursor;
				base->is_closed = (samples & 1) != 0;
				base->markup_stream = (samples & 2) != 0;
				base->prefixed_by_markup = (samples & 4) != 0;
				base->unsigned_num = (samples & 8) != 0;
				std::memcpy(entry, base, sizeof(*base));
				orig(base);
				next(entry);
				if (std::memcmp(base, entry, sizeof(*base))) {
					std::fprintf(stderr, "Trim differs for extent %zu, indent %zu, cursor %zu\n",
						     extent, indent, cursor);
					return 1;
				}
				++samples;
			}
		}
	}
	std::printf("%lu\n", samples);
	dlclose(right);
	dlclose(left);
	return munmap(pages, map_size) != 0;
}
