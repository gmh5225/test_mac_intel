#include <capstone/capstone.h>
#include <dlfcn.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>

template <typename T>
T symbol(void *image, const char *name) {
  auto *address = dlsym(image, name);
  if (!address)
    std::abort();
  return reinterpret_cast<T>(address);
}

struct Api {
  void *image;
  decltype(&cs_open) open;
  decltype(&cs_close) close;
  decltype(&cs_option) option;
  decltype(&cs_disasm_iter) next;
  decltype(&cs_malloc) allocate;
  decltype(&cs_free) free;

  explicit Api(const char *filename)
      : image(dlopen(filename, RTLD_NOW | RTLD_LOCAL)),
        open(symbol<decltype(open)>(image, "cs_open")),
        close(symbol<decltype(close)>(image, "cs_close")),
        option(symbol<decltype(option)>(image, "cs_probe_thumb_option")),
        next(symbol<decltype(next)>(image, "cs_disasm_iter")),
        allocate(symbol<decltype(allocate)>(image, "cs_malloc")),
        free(symbol<decltype(free)>(image, "cs_free")) {}
  ~Api() { dlclose(image); }
};

struct Result {
  bool valid;
  size_t consumed;
  uint64_t address;
  unsigned id;
  uint16_t size;
  bool illegal;
  uint64_t alias_id;
  bool is_alias, uses_alias_details;
  std::array<uint8_t, 24> bytes;
  bool operator==(const Result &) const = default;
};

struct Reader {
  const Api &api;
  csh handle;
  cs_insn *instruction;

  Reader(const Api &api, unsigned mode) : api(api) {
    if (api.open(CS_ARCH_ARM, cs_mode(mode | CS_MODE_THUMB), &handle) ||
        api.option(handle, CS_OPT_TEXT, CS_OPT_OFF))
      std::abort();
    instruction = api.allocate(handle);
    if (!instruction)
      std::abort();
  }
  ~Reader() {
    api.free(instruction, 1);
    api.close(&handle);
  }

  Result decode(const uint8_t *code, size_t length) const {
    uint64_t address = 0x123400;
    const uint8_t *cursor = code;
    const bool valid = api.next(handle, &cursor, &length, &address, instruction);
    Result result{valid, size_t(cursor - code), address, 0, 0, false, 0, false, false, {}};
    if (valid) {
      result.id = instruction->id;
      result.size = instruction->size;
      result.illegal = instruction->illegal;
      result.alias_id = instruction->alias_id;
      result.is_alias = instruction->is_alias;
      result.uses_alias_details = instruction->usesAliasDetails;
      if (result.size > result.bytes.size() || instruction->mnemonic[0] || instruction->op_str[0])
        std::abort();
      std::copy_n(instruction->bytes, result.size, result.bytes.begin());
    }
    return result;
  }
};

int main(int argc, char **argv) {
  if (argc != 3)
    return 1;
  const Api base(argv[1]), entry(argv[2]);
  unsigned comparisons = 0;
  const auto compare = [&](const Reader &a, const Reader &b, const uint8_t *code,
                           size_t length, unsigned word) {
    const Result old = a.decode(code, length), fresh = b.decode(code, length);
    if (old != fresh) {
      std::cerr << std::hex << word << " with input length " << length
                << " differed in Thumb disassembly\n";
      std::abort();
    }
    ++comparisons;
    return old;
  };
  for (unsigned mode : {0u, unsigned(CS_MODE_V8), unsigned(CS_MODE_MCLASS),
                        unsigned(CS_MODE_MCLASS | CS_MODE_V8)}) {
    for (unsigned block : {0u, 0xbf04u, 0xbf18u}) {
      for (unsigned word = 0; word <= 0xffffu; ++word) {
        const Reader a(base, mode), b(entry, mode);
        if (block) {
          const uint8_t prefix[2] = {uint8_t(block), uint8_t(block >> 8)};
          compare(a, b, prefix, 2, block);
        }
        const uint8_t bytes[2] = {uint8_t(word), uint8_t(word >> 8)};
        compare(a, b, bytes, 2, word);
        // The next instruction checks whether both readers consumed the
        // same predicate slot, including after a failed encoding.
        const uint8_t tail[2] = {0, 0x20};
        compare(a, b, tail, 2, 0x2000);
      }
    }
  }
  for (unsigned length = 0; length < 2; ++length) {
    const Reader a(base, 0), b(entry, 0);
    const uint8_t bytes[2] = {0, 0x20};
    compare(a, b, bytes, length, 0x2000);
  }
  // Use VPSTE and its predicable successors from the MVE bitops fixtures.
  // Insert a 16-bit integer instruction while the VPT block is active.
  const uint8_t vpt[] = {0x71, 0xfe, 0x4d, 0x8f};
  const uint8_t move[] = {0x00, 0x20};
  const uint8_t vector[] = {0xb0, 0xff, 0xc2, 0x05};
  for (unsigned mode : {unsigned(CS_MODE_V8), unsigned(CS_MODE_V8 | CS_MODE_MCLASS)}) {
    const Reader a(base, mode), b(entry, mode);
    const auto predicate = compare(a, b, vpt, sizeof(vpt), 0xfe71);
    if ((mode & CS_MODE_MCLASS) && !predicate.valid)
      std::abort();
    compare(a, b, move, sizeof(move), 0x2000);
    compare(a, b, vector, sizeof(vector), 0xffb0);
    compare(a, b, move, sizeof(move), 0x2000);
  }
  std::cout << comparisons << '\n';
}
