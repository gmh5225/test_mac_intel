
#include <stdio.h>
static bool should_throw;
static int cleaned;
static int fixture_getchar(void) {
  if (should_throw) throw 42;
  return 0;
}
static int fixture_putchar(int value) { cleaned = value; return value; }
#undef getchar
#undef putchar
#define getchar fixture_getchar
#define putchar fixture_putchar
#define _GNU_SOURCE 1
#include <stdint.h>
#include <stdio.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

/* neverd.entry: 0x10000 */
/* neverd.exception: encoding=dwarf-fde, status=complete, personality=__gxx_personality_v0
 * code=[0x10000, 0x10048)
 * highir.structured_regions=0, fallback_regions=0
 * itanium.lsda=0x0, form=call-site, call_sites=1, actions=0, types=0, specs=0
 * itanium.call_site[0]: [0x10014, 0x10034) pad=0x10034
 */
int64_t protected_value(int64_t arg0, int64_t arg1) {
    int64_t var_m20;
    int64_t t8_1;

    var_m20 = arg0;
    try {
        if (arg1) {
            getchar();
        } else {
            getchar();
        }
    } catch (...) {
        /* unwind cleanup */
        putchar(var_m20);
        throw;
    }
    t8_1 = var_m20;
    return t8_1;
}

int main(void) {
  for (int branch = 0; branch != 2; ++branch) {
    should_throw = false;
    cleaned = 0;
    if (protected_value(7, branch) != 7 || cleaned) return 1;
    should_throw = true;
    try { protected_value(7, branch); return 2; }
    catch (int value) { if (value != 42 || cleaned != 7) return 3; }
  }
  return 0;
}
