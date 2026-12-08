#include <capstone/capstone.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
unsigned long long iterCalls;
unsigned long long oneCalls;

struct CheckRoute {
  ~CheckRoute() {
    const char *expected = std::getenv("VERIFY_PUBLIC_TEXT");
    if (!expected)
      return;
    const char *actual = iterCalls && oneCalls ? "both" : iterCalls ? "iter" : oneCalls ? "one" : "none";
    if (std::strcmp(expected, actual) != 0) {
      std::fprintf(stderr, "Expected public text route %s, observed %s (%llu iter, %llu one)\n",
                   expected, actual, iterCalls, oneCalls);
      std::abort();
    }
  }
} check;
}

extern "C" bool neverd_probe_public_iter(csh handle, const uint8_t **code,
                                         size_t *size, uint64_t *address,
                                         cs_insn *insn) {
  ++iterCalls;
  return cs_disasm_iter(handle, code, size, address, insn);
}

extern "C" bool neverd_probe_public_one(csh handle, const uint8_t *code,
                                        size_t size, uint64_t address,
                                        cs_insn *insn) {
  ++oneCalls;
  return cs_disasm_iter(handle, &code, &size, &address, insn);
}
