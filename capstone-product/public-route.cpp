#include <capstone/capstone.h>
#include <cstdio>
#include <cstdlib>

namespace {
unsigned long long calls;
struct CheckRoute {
  ~CheckRoute() {
    const char *value = std::getenv("VERIFY_PUBLIC_TEXT");
    if (value && ((value[0] == '1') != (calls != 0))) {
      std::fprintf(stderr, "Expected public text route %s, observed %llu calls\n", value, calls);
      std::abort();
    }
  }
} check;
}
extern "C" bool __wrap_X86_disasmIterText(csh handle, const uint8_t **code,
                                         size_t *size, uint64_t *address,
                                         cs_insn *insn) {
  ++calls;
  return cs_disasm_iter(handle, code, size, address, insn);
}

