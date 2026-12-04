#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint64_t hash, records, accepted, details, synthetic;
} totals;

static void digest(totals *t, const void *data, size_t len)
{
    const unsigned char *p = (const unsigned char *)data;
    uint64_t h = t->hash;
    while (len >= 8) {
        uint64_t word;
        memcpy(&word, p, 8);
        h = (h ^ word) * UINT64_C(0x9e3779b185ebca87);
        h = (h << 29) | (h >> 35);
        p += 8;
        len -= 8;
    }
    while (len--) h = (h ^ *p++) * UINT64_C(0x100000001b3);
    t->hash = h;
}

static size_t record(csh handle, const uint8_t *input, size_t length,
                     uint64_t address, unsigned seed, int detail, totals *t)
{
    cs_insn insn;
    cs_detail info;
    const uint8_t *cursor = input;
    uint64_t ip = address;
    size_t left = length;
    memset(&insn, seed & 255, sizeof(insn));
    memset(&info, seed & 255, sizeof(info));
    insn.detail = &info;
    bool ok = cs_disasm_iter(handle, &cursor, &left, &ip, &insn);
    cs_err error = cs_errno(handle);
    if (insn.detail != &info || left > length || cursor != input + (length - left) ||
        (ok && length == left)) exit(4);
    uint64_t meta[] = {address, length, length - left, ip, ok, error};
    digest(t, meta, sizeof(meta));
    insn.detail = NULL;
    digest(t, &insn, sizeof(insn));
    digest(t, &info, sizeof(info));
    if (ok && detail) {
        cs_regs reads = {0}, writes = {0};
        uint8_t nr = 0, nw = 0;
        insn.detail = &info;
        error = cs_regs_access(handle, &insn, reads, &nr, writes, &nw);
        digest(t, &error, sizeof(error));
        digest(t, &nr, 1);
        digest(t, &nw, 1);
        digest(t, reads, sizeof(reads));
        digest(t, writes, sizeof(writes));
        ++t->details;
    }
    ++t->records;
    t->accepted += ok;
    return ok ? length - left : 0;
}

#ifdef TRACE_RESERVED_ASSERTIONS
#include <sys/types.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>

static unsigned option_index;

static unsigned reserved_width(uint32_t word)
{
    unsigned function = (word >> 12) & 7;
    unsigned group = word >> 26;
    if ((word & 0x7f) == 0x7b && (group == 0x10 || group == 0x12 || group == 0x14) &&
        (function == 6 || function == 7)) {
        unsigned immediate = ((word >> 25) & 1) | (((word >> 20) & 31) << 1);
        unsigned width = function == 7 ? 3 : 4;
        return immediate >= (1u << width) ? width : 0;
    }
    if ((word & UINT32_C(0xc000707f)) == UINT32_C(0xc000105b) &&
        ((word >> 25) & 31) >= 4) return 2;
    return 0;
}

static size_t record_guarded(csh handle, const uint8_t *input, size_t length,
                             uint64_t address, unsigned seed, int detail, totals *t)
{
    uint32_t word = length < 4 ? 0 : (uint32_t)input[0] | ((uint32_t)input[1] << 8) |
        ((uint32_t)input[2] << 16) | ((uint32_t)input[3] << 24);
    unsigned width = reserved_width(word);
    if (!width) return record(handle, input, length, address, seed, detail, t);
    int fd[2], status = 0;
    if (pipe(fd)) exit(20);
    pid_t child = fork();
    if (child < 0) exit(21);
    if (!child) {
        close(fd[0]);
        if (dup2(fd[1], STDERR_FILENO) < 0) _exit(22);
        close(fd[1]);
        record(handle, input, length, address, seed, detail, t);
        _exit(0);
    }
    close(fd[1]);
    char message[4096], buffer[512];
    size_t size = 0;
    ssize_t nr;
    while ((nr = read(fd[0], buffer, sizeof buffer)) > 0) {
        size_t keep = (size_t)nr > sizeof message - 1 - size ? sizeof message - 1 - size : (size_t)nr;
        memcpy(message + size, buffer, keep);
        size += keep;
    }
    message[size] = 0;
    close(fd[0]);
    if (nr < 0 || waitpid(child, &status, 0) != child) exit(23);
    if (WIFEXITED(status) && !WEXITSTATUS(status))
        return record(handle, input, length, address, seed, detail, t);

    char routine[48];
    snprintf(routine, sizeof routine, "decodeUImmOperand_%u", width);
    if (!WIFSIGNALED(status) || WTERMSIG(status) != SIGABRT ||
        !strstr(message, routine) || !strstr(message, "Invalid immediate")) {
        fprintf(stderr, "unexpected outcome %08" PRIx32 " %d %s\n", word, status, message);
        exit(24);
    }
    fprintf(stderr, "reserved %u %u %08" PRIx32 " %" PRIu64 " %zu\n", width, option_index, word, address, length);
    uint64_t event[] = {UINT64_MAX, width, option_index, word, address, length};
    digest(t, event, sizeof event);
    ++t->records;
    return 0;
}
#else
#define record_guarded record
#endif


int main(int argc, char **argv)
{
#ifdef TRACE_RESERVED_ASSERTIONS
    struct rlimit no_core = {0, 0};
    if (setrlimit(RLIMIT_CORE, &no_core)) return 25;
#endif
    if (argc != 2) return 2;
    FILE *f = fopen(argv[1], "rb");
    if (!f || fseek(f, 0, SEEK_END)) return 2;
    long count = ftell(f);
    if (count != 16896 || fseek(f, 0, SEEK_SET)) return 2;
    uint8_t *data = (uint8_t *)malloc((size_t)count);
    if (!data || fread(data, 1, (size_t)count, f) != (size_t)count) return 2;
    fclose(f);
    const unsigned ext = CS_MODE_RISCV_C | CS_MODE_RISCV_A | CS_MODE_RISCV_FD;
    const unsigned modes[] = { CS_MODE_RISCV32 | ext, CS_MODE_RISCV64 | ext };
    const unsigned details[] = { CS_OPT_OFF, CS_OPT_ON, CS_OPT_ON | CS_OPT_DETAIL_REAL,
                                 CS_OPT_ON | CS_OPT_DETAIL_UNCOMPRESSED_REAL };
    const unsigned syntaxes[] = { CS_OPT_SYNTAX_DEFAULT, CS_OPT_SYNTAX_REAL,
                                  CS_OPT_SYNTAX_UNCOMPRESSED_REAL, CS_OPT_SYNTAX_NOREGNAME };
    totals t = {UINT64_C(0xcbf29ce484222325), 0, 0, 0, 0};
    for (unsigned m = 0; m < 2; ++m)
    for (unsigned s = 0; s < 4; ++s)
    for (unsigned dt = 0; dt < 4; ++dt)
    for (unsigned text = 0; text < 2; ++text) {
#ifdef TRACE_RESERVED_ASSERTIONS
        option_index = ((m * 4 + s) * 4 + dt) * 2 + text;
#endif
        const unsigned detail = details[dt];
        csh h = 0;
        if (cs_open(CS_ARCH_RISCV, (cs_mode)modes[m], &h) != CS_ERR_OK ||
            cs_option(h, CS_OPT_SYNTAX, syntaxes[s]) != CS_ERR_OK ||
            cs_option(h, CS_OPT_DETAIL, detail) != CS_ERR_OK ||
            cs_option(h, CS_OPT_TEXT, text ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK) return 3;
        for (size_t off = 0; off < (size_t)count;) {
            size_t used = record_guarded(h, data + off, (size_t)count - off, 7952 + off,
                                 (unsigned)off, detail, &t);
            off += used ? used : 2;
        }
        for (unsigned i = 0; i < 257; ++i) {
            uint32_t v = UINT32_C(0x9e3779b9) * (i + 1);
            uint8_t bytes[] = {(uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24)};
            for (size_t n = 0; n <= 4; ++n) {
                record_guarded(h, bytes, n, UINT64_C(0xfffffff0) + i, i, detail, &t);
                ++t.synthetic;
            }
        }
        if (cs_close(&h) != CS_ERR_OK) return 3;
    }
    free(data);
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
           t.records, t.accepted, t.details, t.synthetic, t.hash);
    return t.synthetic != 64 * 257 * 5 || t.records <= t.synthetic || !t.details;
}
