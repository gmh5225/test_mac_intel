// Time one decoder on one code section: world LIB ARCH MODE REPEATS FILE [ADDRESS]
#include <capstone/capstone.h>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
extern "C" {
#include "counts.h"
int rs_run(const char *, const char *, uint32_t, const uint8_t *, size_t, uint32_t, counts *);
int c_run(const char *, const char *, unsigned, const uint8_t *, size_t, unsigned, counts *);
}

static uint64_t text_sum(const char *s) {
  size_t n = std::strlen(s);
  return n + (n ? (unsigned char)s[n - 1] : 0);
}

template <class Operands>
static int capstone_loop(csh h, unsigned mode, const uint8_t *bytes, size_t len,
                         unsigned repeats, unsigned step, counts *out, Operands operands) {
  cs_insn *insn = cs_malloc(h);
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
  cs_arch a = arch[0] == 'x' ? CS_ARCH_X86 : arch == "a64" ? CS_ARCH_AARCH64 : CS_ARCH_ARM;
  cs_mode m = arch == "x64"   ? CS_MODE_64
              : arch == "x32" ? CS_MODE_32
              : arch == "a64" ? CS_MODE_ARM
              : arch == "t32" ? CS_MODE_THUMB
                              : CS_MODE_ARM;
  if (cs_open(a, m, &h) != CS_ERR_OK)
    return 1;
  bool text = mode == FORMAT || mode == DETAIL, detail = mode == OPERANDS || mode == DETAIL;
  if (cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK ||
      cs_option(h, CS_OPT_TEXT, text ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK)
    return 1;
  int r;
  if (a == CS_ARCH_X86)
    r = capstone_loop(h, mode, bytes, len, repeats, 1, out, [](const cs_detail *d) {
      uint64_t s = 0;
      for (unsigned i = 0; i < d->x86.op_count; i++) {
        const auto &o = d->x86.operands[i];
        s += o.type;
        if (o.type == X86_OP_REG)
          s += o.reg;
        else if (o.type == X86_OP_MEM)
          s += (uint64_t)o.mem.base + o.mem.index + o.mem.scale + o.mem.disp;
        else
          s += o.imm;
      }
      return s;
    });
  else if (a == CS_ARCH_AARCH64)
    r = capstone_loop(h, mode, bytes, len, repeats, 4, out, [](const cs_detail *d) {
      uint64_t s = 0;
      for (unsigned i = 0; i < d->aarch64.op_count; i++) {
        const auto &o = d->aarch64.operands[i];
        s += o.type;
        if (o.type == AARCH64_OP_REG)
          s += o.reg;
        else if (o.type == AARCH64_OP_MEM)
          s += (uint64_t)o.mem.base + o.mem.index + o.mem.disp;
        else
          s += o.imm;
      }
      return s;
    });
  else
    r = capstone_loop(h, mode, bytes, len, repeats, arch == "t32" ? 2 : 4, out,
                      [](const cs_detail *d) {
                        uint64_t s = 0;
                        for (unsigned i = 0; i < d->arm.op_count; i++) {
                          const auto &o = d->arm.operands[i];
                          s += o.type;
                          if (o.type == ARM_OP_REG)
                            s += o.reg;
                          else if (o.type == ARM_OP_MEM)
                            s += (uint64_t)o.mem.base + o.mem.index + o.mem.disp;
                          else
                            s += o.imm;
                        }
                        return s;
                      });
  cs_close(&h);
  return r;
}

int main(int argc, char **argv) {
  if (argc < 6)
    return fprintf(stderr, "world LIB ARCH MODE REPEATS FILE\n"), 2;
  std::string lib = argv[1], arch = argv[2], name = argv[3];
  unsigned mode = name == "scan" ? SCAN : name == "operands" ? OPERANDS : name == "format" ? FORMAT : DETAIL;
  unsigned repeats = std::atoi(argv[4]);
  std::ifstream f(argv[5], std::ios::binary);
  std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(f), {}};
  auto run = [&](unsigned n, counts *c) {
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
    repeats = ns > 0 ? unsigned(60e6 / ns) + 1 : 1000;
  }
  timespec a, b;
  auto w0 = std::chrono::steady_clock::now();
  clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &a);
  run(repeats, &c);
  clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &b);
  auto w1 = std::chrono::steady_clock::now();
  double cpu = (b.tv_sec - a.tv_sec) * 1e9 + (b.tv_nsec - a.tv_nsec);
  double wall = std::chrono::duration<double, std::nano>(w1 - w0).count();
  if (c.ok != warm.ok * repeats || c.bad != warm.bad * repeats)
    return fprintf(stderr, "unstable\n"), 4;
  printf("{\"lib\":\"%s\",\"arch\":\"%s\",\"mode\":\"%s\",\"repeats\":%u,\"bytes\":%zu,\"ok\":%llu,"
         "\"bad\":%llu,\"sum\":%llu,\"cpu_ns\":%.0f,\"wall_ns\":%.0f,\"ns_per_insn\":%.3f,\"mb_s\":%.1f}\n",
         lib.c_str(), arch.c_str(), name.c_str(), repeats, bytes.size(), (unsigned long long)warm.ok,
         (unsigned long long)warm.bad, (unsigned long long)c.sum, cpu, wall,
         cpu / repeats / (warm.ok + warm.bad), bytes.size() * double(repeats) / cpu * 1e9 / 1048576);
}
