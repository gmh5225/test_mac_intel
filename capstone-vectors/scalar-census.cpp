#include <capstone/capstone.h>

#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

enum Family { Relative, StackControl, StackRegisters, Vector, Memory, Other, Invalid, Count };
static constexpr std::array Names{"relative", "stack-control", "stack-registers",
                                  "vex-evex", "legacy-memory", "legacy-other", "invalid"};

static Family classify(const cs_insn &insn) {
  const uint8_t *bytes = insn.bytes;
  const unsigned n = insn.size;
  const unsigned first = bytes[0];
  if ((n == 2 && ((first >= 0x70 && first <= 0x7f) || first == 0xeb)) ||
      (n == 5 && (first == 0xe8 || first == 0xe9)) ||
      (n == 6 && first == 0x0f && bytes[1] >= 0x80 && bytes[1] <= 0x8f))
    return Relative;
  if ((n == 1 && first == 0xc3) || (n == 3 && first == 0xc2) ||
      (n == 2 && first == 0x6a) || (n == 5 && first == 0x68))
    return StackControl;
  if ((n == 1 && first >= 0x50 && first <= 0x5f) ||
      (n == 2 && first >= 0x40 && first <= 0x4f &&
       bytes[1] >= 0x50 && bytes[1] <= 0x5f))
    return StackRegisters;

  unsigned op = 0;
  while (op < n) {
    const unsigned b = bytes[op];
    if (!((b >= 0x40 && b <= 0x4f) || b == 0x26 || b == 0x2e ||
          b == 0x36 || b == 0x3e || b == 0x64 || b == 0x65 || b == 0x66 ||
          b == 0x67 || b == 0xf0 || b == 0xf2 || b == 0xf3))
      break;
    ++op;
  }
  if (op < n && (bytes[op] == 0xc4 || bytes[op] == 0xc5 || bytes[op] == 0x62))
    return Vector;
  const cs_x86 &x86 = insn.detail->x86;
  for (unsigned i = 0; i < x86.op_count; ++i)
    if (x86.operands[i].type == X86_OP_MEM)
      return Memory;
  return Other;
}

struct Span {
  size_t offset = 0;
  size_t size = 0;
  uint64_t address = 0;
};

int main(int argc, char **argv) {
  if (argc != 4)
    return 1;
  std::ifstream file(argv[1], std::ios::binary), indices(argv[2]);
  if (!file || !indices)
    return 2;
  const std::vector<uint8_t> input{std::istreambuf_iterator<char>(file), {}};
  std::array<std::ofstream, Count> subsets;
  std::array<size_t, Count> counts{};
  std::array<size_t, Count> spans{};
  std::array<size_t, Count> bytes{};
  for (unsigned i = 0; i < Count; ++i) {
    subsets[i].open(std::string(argv[3]) + "." + Names[i] + ".tsv");
    if (!subsets[i])
      return 3;
  }
  csh handle;
  if (cs_open(CS_ARCH_X86, CS_MODE_64, &handle) ||
      cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
      cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) ||
      cs_option(handle, CS_OPT_TEXT, CS_OPT_ON))
    return 4;
  cs_insn *record = cs_malloc(handle);
  if (!record)
    return 5;

  Span s;
  while (indices >> s.offset >> s.size >> s.address) {
    if (!s.size || s.offset > input.size() || s.size > input.size() - s.offset)
      return 6;
    const uint8_t *code = input.data() + s.offset;
    size_t rem = s.size;
    uint64_t address = s.address;
    Span fragment;
    Family previous = Invalid;
    auto flush = [&]() {
      if (fragment.size) {
        subsets[previous] << fragment.offset << ' ' << fragment.size << ' '
                          << fragment.address << '\n';
        ++spans[previous];
      }
    };
    while (rem) {
      const uint8_t *start = code;
      const size_t old_rem = rem;
      const uint64_t ip = address;
      const bool valid = cs_disasm_iter(handle, &code, &rem, &address, record);
      const size_t size = valid ? record->size : 1;
      if (!size || size > old_rem)
        return 7;
      if (valid) {
        if (code != start + size || rem != old_rem - size ||
            address != ip + size || record->address != ip ||
            !record->detail || record->detail->x86.op_count > 8)
          return 8;
      } else {
        code = start + 1;
        rem = old_rem - 1;
        address = ip + 1;
      }
      const Family family = valid ? classify(*record) : Invalid;
      ++counts[family];
      bytes[family] += size;
      if (family == previous && fragment.size) {
        fragment.size += size;
      } else {
        flush();
        fragment = {size_t(start - input.data()), size, ip};
        previous = family;
      }
    }
    flush();
  }
  if (!indices.eof())
    return 9;
  cs_free(record, 1);
  cs_close(&handle);
  for (unsigned i = 0; i < Count; ++i) {
    subsets[i].close();
    if (!subsets[i])
      return 10;
    std::cout << Names[i] << ' ' << counts[i] << ' ' << spans[i] << ' ' << bytes[i] << '\n';
  }
}
