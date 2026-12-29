// Time one decoder on one code section: world LIB ARCH MODE REPEATS FILE [ADDRESS]
#include <capstone/capstone.h>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include <unistd.h>
#ifdef __APPLE__
#include <libproc.h>
#endif
#ifdef __linux__
#include <linux/perf_event.h>
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif
extern "C" {
#include "counts.h"
int rs_run(const char *, const char *, uint32_t, const uint8_t *, size_t, uint32_t, counts *);
int c_run(const char *, const char *, unsigned, const uint8_t *, size_t, unsigned, counts *);
}

// Instructions and cycles of this process, where the system reports them.
struct Counters {
  uint64_t instructions = 0, cycles = 0, fast = 0;
#ifdef __linux__
  int fd[2] = {-1, -1};
  Counters() {
    for (int i = 0; i < 2; i++) {
      perf_event_attr a{};
      a.type = PERF_TYPE_HARDWARE;
      a.size = sizeof(a);
      a.config = i ? PERF_COUNT_HW_CPU_CYCLES : PERF_COUNT_HW_INSTRUCTIONS;
      a.exclude_kernel = 1;
      fd[i] = (int)syscall(SYS_perf_event_open, &a, 0, -1, -1, 0);
    }
  }
#endif
  void read() {
#ifdef __APPLE__
    rusage_info_v6 r;
    if (!proc_pid_rusage(getpid(), RUSAGE_INFO_V6, (rusage_info_t *)&r))
      instructions = r.ri_instructions, cycles = r.ri_cycles, fast = r.ri_pcycles;
#elif defined(__linux__)
    uint64_t v[2] = {0, 0};
    for (int i = 0; i < 2; i++)
      if (fd[i] >= 0 && ::read(fd[i], &v[i], 8) != 8)
        v[i] = 0;
    instructions = v[0], cycles = v[1], fast = v[1];
#endif
  }
};

// Touch the text and nothing more, as in c_rivals.c.
static uint64_t text_sum(const char *s) { return (unsigned char)s[0]; }

template <class Operands>
static int capstone_loop(csh h, unsigned mode, const uint8_t *bytes, size_t len,
                         unsigned repeats, unsigned step, counts *out, Operands operands) {
  cs_insn *insn = cs_malloc(h);
  if (!insn) return 1;
  for (unsigned r = 0; r < repeats; r++) {
    const uint8_t *at = bytes;
    size_t left = len;
    uint64_t address = 0x100000;
    while (left >= step) {
      if (!cs_disasm_iter(h, &at, &left, &address, insn)) {
        out->bad++;
        at += step, left -= step, address += step;
        continue;
      }
      out->ok++;
      out->sum += insn->id;
      if (mode == OPERANDS || mode == DETAIL)
        out->sum += operands(insn->detail);
      if (mode == FORMAT || mode == DETAIL)
        out->sum += text_sum(insn->mnemonic) + text_sum(insn->op_str);
    }
  }
  cs_free(insn, 1);
  return 0;
}

static int capstone_run(const std::string &arch, unsigned mode, const uint8_t *bytes,
                        size_t len, unsigned repeats, counts *out) {
  csh h;
  cs_arch a = arch == "mips64el" ? CS_ARCH_MIPS :
              arch == "sparc64" ? CS_ARCH_SPARC :
              arch == "esp32" ? CS_ARCH_XTENSA :
              arch == "ppc" ? CS_ARCH_PPC :
              arch == "rv64" ? CS_ARCH_RISCV :
              arch[0] == 'x' ? CS_ARCH_X86 : arch == "a64" ? CS_ARCH_AARCH64 : CS_ARCH_ARM;
  cs_mode m = arch == "mips64el" ? CS_MODE_MIPS64
              : arch == "sparc64" ? cs_mode(CS_MODE_BIG_ENDIAN | CS_MODE_V9 | CS_MODE_64)
              : arch == "esp32" ? CS_MODE_XTENSA_ESP32
              : arch == "x16" ? CS_MODE_16
              : arch == "ppc" ? CS_MODE_64
              : arch == "rv64" ? cs_mode(CS_MODE_RISCV64 | CS_MODE_RISCV_C)
              : arch == "x64"   ? CS_MODE_64
              : arch == "x32" ? CS_MODE_32
              : arch == "a64" ? CS_MODE_ARM
              : arch == "t32" ? CS_MODE_THUMB
                              : CS_MODE_ARM;
  if (cs_open(a, m, &h) != CS_ERR_OK)
    return 1;
  // CS_OPT_TEXT=OFF omits the operands even with CS_OPT_DETAIL enabled.
  // Request real detail in both cases; OPERANDS ignores the rendered text.
  bool text = mode != SCAN, detail = mode == OPERANDS || mode == DETAIL;
  if (cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK ||
      cs_option(h, CS_OPT_TEXT, text ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK)
    return 1;
  // The type of every operand and one word of its value, as in c_rivals.c.
  auto read = [](const auto &d) {
    uint64_t s = 0;
    for (unsigned i = 0; i < d.op_count; i++)
      {
        uint32_t value;
        std::memcpy(&value, &d.operands[i].reg, sizeof(value));
        s += uint64_t(d.operands[i].type) + value;
      }
    return s;
  };
  int r;
  if (a == CS_ARCH_X86)
    r = capstone_loop(h, mode, bytes, len, repeats, 1, out, [&](const cs_detail *d) { return read(d->x86); });
  else if (a == CS_ARCH_MIPS)
    r = capstone_loop(h, mode, bytes, len, repeats, 4, out, [&](const cs_detail *d) { return read(d->mips); });
  else if (a == CS_ARCH_SPARC)
    r = capstone_loop(h, mode, bytes, len, repeats, 4, out, [&](const cs_detail *d) { return read(d->sparc); });
  else if (a == CS_ARCH_XTENSA)
    r = capstone_loop(h, mode, bytes, len, repeats, 1, out, [](const cs_detail *d) {
      uint64_t sum = 0;
      for (unsigned i = 0; i < d->xtensa.op_count; i++) {
        const auto &op = d->xtensa.operands[i];
        uint32_t value;
        const auto *repr = reinterpret_cast<const unsigned char *>(&op);
        std::memcpy(&value, repr + offsetof(cs_xtensa_op, reg), sizeof(value));
        sum += uint64_t(op.type) + value;
      }
      return sum;
    });
  else if (a == CS_ARCH_PPC)
    r = capstone_loop(h, mode, bytes, len, repeats, 4, out, [&](const cs_detail *d) { return read(d->ppc); });
  else if (a == CS_ARCH_RISCV)
    r = capstone_loop(h, mode, bytes, len, repeats, 2, out, [&](const cs_detail *d) { return read(d->riscv); });
  else if (a == CS_ARCH_AARCH64)
    r = capstone_loop(h, mode, bytes, len, repeats, 4, out, [&](const cs_detail *d) { return read(d->aarch64); });
  else
    r = capstone_loop(h, mode, bytes, len, repeats, arch == "t32" ? 2 : 4, out,
                      [&](const cs_detail *d) { return read(d->arm); });
  cs_close(&h);
  return r;
}

// Diagnostic pass outside the timed race: fingerprint every accepted and
// rejected boundary. Matching totals alone can hide a different traversal.
static int x86_boundaries(const std::string &arch, const uint8_t *bytes, size_t len, counts *out) {
  csh h;
  if (cs_open(CS_ARCH_X86, arch == "x64" ? CS_MODE_64 : arch == "x16" ? CS_MODE_16 : CS_MODE_32, &h) != CS_ERR_OK ||
      cs_option(h, CS_OPT_TEXT, CS_OPT_OFF) != CS_ERR_OK)
    return 1;
  cs_insn *insn = cs_malloc(h);
  if (!insn) return 1;
  uint64_t address = 0x100000;
  while (len) {
    const uint8_t *start = bytes;
    bool ok = cs_disasm_iter(h, &bytes, &len, &address, insn);
    if (ok) {
      out->ok++;
    } else {
      out->bad++;
      bytes++, len--, address++;
    }
    out->sum = (out->sum ^ ((bytes - start) * 2 + ok)) * 1099511628211ULL;
  }
  cs_free(insn, 1);
  cs_close(&h);
  return 0;
}

int main(int argc, char **argv) {
  // A decoder that crashes must not wait for the system's crash reporter.
  for (int s : {SIGSEGV, SIGBUS, SIGABRT, SIGILL, SIGTRAP})
    std::signal(s, [](int n) { _exit(128 + n); });
  if (argc < 6)
    return fprintf(stderr, "world LIB ARCH MODE REPEATS FILE\n"), 2;
  std::string lib = argv[1], arch = argv[2], name = argv[3];
  unsigned mode = name == "boundaries" ? 4 : name == "scan" ? SCAN : name == "operands" ? OPERANDS : name == "format" ? FORMAT : DETAIL;
  unsigned repeats = std::atoi(argv[4]);
  std::ifstream f(argv[5], std::ios::binary);
  std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(f), {}};
  if (!f || bytes.empty())
    return fprintf(stderr, "missing or empty input: %s\n", argv[5]), 2;
  auto run = [&](unsigned n, counts *c) {
    if (lib == "capstone" && mode == 4)
      return x86_boundaries(arch, bytes.data(), bytes.size(), c);
    if (lib == "capstone")
      return capstone_run(arch, mode, bytes.data(), bytes.size(), n, c);
    if (c_run(lib.c_str(), arch.c_str(), mode, bytes.data(), bytes.size(), n, c) == 0)
      return 0;
    return rs_run(lib.c_str(), arch.c_str(), mode, bytes.data(), bytes.size(), n, c);
  };
  counts warm{}, c{};
  if (run(1, &warm))
    return fprintf(stderr, "unsupported %s %s\n", lib.c_str(), arch.c_str()), 3;
  // repeats == 0: calibrate to about 60 ms of CPU time
  if (!repeats) {
    std::clock_t t = std::clock();
    counts w{};
    run(1, &w);
    double ns = double(std::clock() - t) * 1e9 / CLOCKS_PER_SEC;
    repeats = ns > 0 ? unsigned(90e6 / ns) + 1 : 1000;
  }
  timespec a, b;
  Counters k0, k1;
  k0.read();
  auto w0 = std::chrono::steady_clock::now();
  clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &a);
  if (run(repeats, &c)) return 4;
  clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &b);
  auto w1 = std::chrono::steady_clock::now();
#ifdef __linux__
  k1.fd[0] = k0.fd[0], k1.fd[1] = k0.fd[1];
#endif
  k1.read();
  double cpu = (b.tv_sec - a.tv_sec) * 1e9 + (b.tv_nsec - a.tv_nsec);
  double wall = std::chrono::duration<double, std::nano>(w1 - w0).count();
  if (c.ok != warm.ok * repeats || c.bad != warm.bad * repeats || c.sum != warm.sum * repeats)
    return fprintf(stderr, "unstable\n"), 4;
  printf("{\"lib\":\"%s\",\"arch\":\"%s\",\"mode\":\"%s\",\"repeats\":%u,\"bytes\":%zu,\"ok\":%llu,"
         "\"bad\":%llu,\"sum\":%llu,\"cpu_ns\":%.0f,\"wall_ns\":%.0f,\"ns_per_insn\":%.3f,\"mb_s\":%.1f,"
         "\"instructions\":%.1f,\"cycles\":%.1f,\"p_share\":%.2f}\n",
         lib.c_str(), arch.c_str(), name.c_str(), repeats, bytes.size(), (unsigned long long)warm.ok,
         (unsigned long long)warm.bad, (unsigned long long)warm.sum, cpu, wall,
         cpu / repeats / (warm.ok + warm.bad), bytes.size() * double(repeats) / cpu * 1e9 / 1048576,
         double(k1.instructions - k0.instructions) / repeats / (warm.ok + warm.bad),
         double(k1.cycles - k0.cycles) / repeats / (warm.ok + warm.bad),
         k1.cycles > k0.cycles ? double(k1.fast - k0.fast) / double(k1.cycles - k0.cycles) : 0);
}
