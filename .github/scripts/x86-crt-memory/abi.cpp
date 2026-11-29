#include <cstddef>
#include <cstring>
#include <type_traits>

using Copy = void *(__cdecl *)(void *, const void *, std::size_t);
using Fill = void *(__cdecl *)(void *, int, std::size_t);
static_assert(sizeof(void *) == 4);
static_assert(std::is_convertible_v<decltype(&::memcpy), Copy>);
static_assert(std::is_convertible_v<decltype(&::memmove), Copy>);
static_assert(std::is_convertible_v<decltype(&::memset), Fill>);

Copy volatile copy_bytes = &::memcpy;
Copy volatile move_bytes = &::memmove;
Fill volatile fill_bytes = &::memset;

int main() {
  unsigned char source[6] = {1, 2, 3, 4, 5, 6};
  unsigned char destination[6] = {};
  if (fill_bytes(destination, 0xa5, 6) != destination ||
      copy_bytes(destination, source, 3) != destination ||
      move_bytes(destination + 1, destination, 4) != destination + 1)
    return 1;
  const unsigned char expected[6] = {1, 1, 2, 3, 0xa5, 0xa5};
  for (unsigned i = 0; i != 6; ++i)
    if (destination[i] != expected[i])
      return 2;
  return 0;
}
