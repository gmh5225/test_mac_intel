#include <capstone/capstone.h>

#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

static bool prefix(uint8_t byte) {
  switch (byte) {
  case 0x26: case 0x2e: case 0x36: case 0x3e: case 0x64: case 0x65:
  case 0x66: case 0x67: case 0xf0: case 0xf2: case 0xf3:
    return true;
  default:
    return (byte & 0xf0) == 0x40;
  }
}

int main(int argc, char **argv) {
  if (argc != 3)
    return 1;
  std::ifstream file(argv[1], std::ios::binary), indices(argv[2]);
  const std::vector<uint8_t> input{std::istreambuf_iterator<char>(file), {}};
  csh handle;
  if (cs_open(CS_ARCH_X86, CS_MODE_64, &handle) ||
      cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) ||
      cs_option(handle, CS_OPT_TEXT, CS_OPT_OFF))
    return 2;
  cs_insn *record = cs_malloc(handle);
  if (!record)
    return 3;

  size_t offset, size;
  uint64_t address;
  std::map<std::string, size_t> counts;
  while (indices >> offset >> size >> address) {
    if (offset > input.size() || size > input.size() - offset)
      return 4;
    const uint8_t *code = input.data() + offset;
    while (size) {
      const uint8_t *start = code;
      if (!cs_disasm_iter(handle, &code, &size, &address, record)) {
        ++counts["invalid"];
        ++code; --size; ++address;
        continue;
      }
      unsigned index = 0;
      while (index < record->size && prefix(start[index]))
        ++index;
      const unsigned lead = index < record->size ? start[index] : 0;
      std::string family;
      switch (lead) {
      case 0x62: family = "evex"; break;
      case 0xc4: family = "vex3"; break;
      case 0xc5: family = "vex2"; break;
      case 0x0f: family = "legacy-0f"; break;
      default: family = "legacy-primary"; break;
      }
      const cs_x86 &x86 = record->detail->x86;
      bool memory = false;
      for (unsigned i = 0; i != x86.op_count; ++i)
        memory |= x86.operands[i].type == X86_OP_MEM;
      ++counts[family + (memory ? "-memory" : "-no-memory")];
    }
  }
  if (!indices.eof())
    return 5;
  cs_free(record, 1);
  cs_close(&handle);
  for (const auto &[name, count] : counts)
    std::cout << name << ' ' << count << '\n';
}

