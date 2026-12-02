#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>

namespace {
struct FormatFrequency {
    unsigned long long calls = 0, bytes = 0, truncated = 0, errors = 0;
};

static std::map<std::string, FormatFrequency> formats;

struct FormatReport {
    ~FormatReport()
    {
        const char *path = std::getenv("CS_BENCH_FORMATS");
        if (!path) return;
        FILE *out = std::fopen(path, "w");
        if (!out) std::abort();
        for (const auto &[fmt, row] : formats) {
            for (unsigned char c : fmt) std::fprintf(out, "%02x", c);
            std::fprintf(out, "\t%llu\t%llu\t%llu\t%llu\n",
                         row.calls, row.bytes, row.truncated, row.errors);
        }
        if (std::fclose(out)) std::abort();
    }
};
static FormatReport report;


} // namespace

extern "C" void cs_bench_note_format(const char *fmt, int result, size_t remaining)
{
    auto &row = formats[fmt];
    ++row.calls;
    if (result < 0) {
        ++row.errors;
    } else {
        row.bytes += static_cast<unsigned>(result);
        row.truncated += static_cast<size_t>(result) > remaining;
    }
}

