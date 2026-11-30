/* Observe ordinary overlapping RAM transfers in a native Linux process. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define COPY(OP)                                                             \
  do {                                                                        \
    if (backward)                                                             \
      __asm__ volatile("std\n\trep " OP "\n\tcld"                             \
                       : "+S"(source), "+D"(destination), "+c"(count)         \
                       : : "cc", "memory");                                   \
    else                                                                      \
      __asm__ volatile("cld\n\trep " OP                                       \
                       : "+S"(source), "+D"(destination), "+c"(count)         \
                       : : "cc", "memory");                                   \
  } while (0)

static int sample(unsigned width, int distance, int backward, int split) {
  _Alignas(64) uint8_t bytes[256];
  for (unsigned i = 0; i < sizeof(bytes); ++i)
    bytes[i] = i * 37 + 11;
  unsigned char *source = bytes + 128;
  unsigned char *destination = source + distance;
  for (int i = 0; i < (split ? 8 : 1); ++i) {
    size_t count = split ? 1 : 8;
    switch (width) {
    case 1: COPY("movsb"); break;
    case 2: COPY("movsw"); break;
    case 4: COPY("movsl"); break;
    default: return 1;
    }
    if (count)
      return 2;
  }
  int displacement = (backward ? -8 : 8) * (int)width;
  if (source - bytes != 128 + displacement ||
      destination - bytes != 128 + distance + displacement)
    return 3;
  printf("%u %d %d %d ", width, distance, backward, split);
  for (size_t i = 0; i < sizeof(bytes); ++i)
    printf("%02x", bytes[i]);
  puts("");
  return 0;
}

int main(void) {
  const int distances[] = {-4, -1, 0, 1, 4};
  for (unsigned width = 1; width <= 4; width *= 2)
    for (unsigned i = 0; i < sizeof(distances) / sizeof(distances[0]); ++i)
      for (int backward = 0; backward <= 1; ++backward)
        for (int split = 0; split <= 1; ++split)
          if (sample(width, distances[i], backward, split))
            return 1;
  return 0;
}
