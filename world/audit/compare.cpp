#ifdef NDEBUG
#error "the boundary audit requires assertions"
#endif
#include <algorithm>
#include <capstone/capstone.h>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <vector>
extern "C" void iced_sizes(unsigned, const uint8_t *, size_t, uint8_t *);
extern "C" void iced_desc(unsigned, const uint8_t *, size_t, size_t, char *);
using Bytes = std::vector<uint8_t>;
static void runs(const Bytes &data, unsigned bits, const Bytes &ic, int mode,
                 Bytes &cs) {
  csh h;
  assert(cs_open(CS_ARCH_X86,
                 cs_mode((bits == 64 ? CS_MODE_64 : CS_MODE_32) |
                         (getenv("AUDIT_INTEL") ? CS_MODE_X86_INTEL : 0)),
                 &h) == CS_ERR_OK);
  assert(cs_option(h, CS_OPT_DETAIL, mode == 2 ? CS_OPT_ON : CS_OPT_OFF) ==
         CS_ERR_OK);
  assert(cs_option(h, CS_OPT_TEXT, mode == 0 ? CS_OPT_OFF : CS_OPT_ON) ==
         CS_ERR_OK);
  auto *insn = cs_malloc(h);
  assert(insn);
  auto decode = [&](size_t pos) {
    const auto *p = data.data() + pos;
    size_t n = data.size() - pos;
    uint64_t ip = 0x100000 + pos;
    if (!cs_disasm_iter(h, &p, &n, &ip, insn)) {
      assert(p == data.data() + pos && n == data.size() - pos &&
             ip == 0x100000 + pos);
      return 0;
    }
    assert(insn->size && insn->size <= 15 &&
           p == data.data() + pos + insn->size &&
           n == data.size() - pos - insn->size &&
           ip == 0x100000 + pos + insn->size);
    return (int)insn->size;
  };
  if (mode == 1) {
    size_t shadow = 0;
    for (size_t pos = 0; pos < data.size(); pos++) {
      cs[pos] = decode(pos);
      shadow += cs[pos] != ic[pos];
    }
    printf("arbitrary-offset differences: %zu\n", shadow);
  }
  size_t a = 0, b = 0, common = 0, diverged = 0, mismatch = 0, cb = 0, ib = 0,
         co = 0, io = 0;
  while (a < data.size() || b < data.size()) {
    assert(a == b);
    auto from = a;
    common++;
    if (cs[a] != ic[b]) {
      if (mode == 1) {
        char buf[512];
        iced_desc(bits, data.data(), data.size(), a, buf);
        printf("%08zx\t%zu\t", a, a);
        for (size_t i = a; i < std::min(data.size(), a + 15); i++)
          printf("%02x", data[i]);
        bool ok = decode(a);
        printf("\tcs=%u %s %s\ticed=%u %s", cs[a], ok ? insn->mnemonic : "-",
               ok ? insn->op_str : "", ic[a], buf);
      }
      mismatch++;
    }
    do {
      bool advanceA = a <= b, advanceB = b <= a;
      if (advanceA) {
        auto l = decode(a);
        assert(cs[a] == l);
        if (l)
          co++;
        else
          cb++;
        a += l ? l : 1;
      }
      if (advanceB) {
        auto l = ic[b];
        if (l)
          io++;
        else
          ib++;
        b += l ? l : 1;
      }
    } while (a != b);
    if (cs[from] != ic[from]) {
      diverged += a - from;
      if (mode == 1)
        printf("\tspan=%zu\n", a - from);
    }
  }
  printf("%s mode=%d bytes=%zu/%zu joint=%zu segments=%zu span_bytes=%zu "
         "cs_ok=%zu cs_bad=%zu iced_ok=%zu iced_bad=%zu\n",
         bits == 64 ? "x64" : "x32", mode, a, data.size(), common, mismatch,
         diverged, co, cb, io, ib);
  cs_free(insn, 1);
  cs_close(&h);
}
int main(int argc, char **argv) {
  std::ifstream f(argv[2], std::ios::binary);
  assert(f);
  Bytes data{std::istreambuf_iterator<char>(f), {}}, ic(data.size()),
      cs(data.size());
  auto bits = atoi(argv[1]);
  iced_sizes(bits, data.data(), data.size(), ic.data());
  for (int mode : {1, 0, 2})
    runs(data, bits, ic, mode, cs);
}
