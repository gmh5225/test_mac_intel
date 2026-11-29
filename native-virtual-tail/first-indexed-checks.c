/* Copyright (C) 2026 NeverD contributors. SPDX-License-Identifier: AGPL-3.0-only
 * Source: https://github.com/NeverSight/NeverD. See LICENSE and NOTICE. */

#define DIRECT_RECEIVER 0
#define recovered_first_slot(c,i) tail_indexed_virtual_zero(c,i)

struct slot_object { uintptr_t *vtable; uint64_t payload; };
struct slot_container { uint64_t unused; void *entries; };
extern uint64_t original_first_slot(void *, uint64_t);
static uintptr_t receiver;
static unsigned calls;
static uint64_t callback(uintptr_t p) {
  receiver = p;
  ++calls;
  return UINT64_C(0xA12345678B987654);
}
int main(void) {
  uintptr_t table[] = {(uintptr_t)&callback};
  struct slot_object objects[16];
  struct slot_object *entries[16];
  for (unsigned i = 0; i < 16; ++i) {
    objects[i].vtable = table;
    entries[i] = (i % 3) ? &objects[i] : 0;
  }
  struct slot_container c = {0, entries};
  for (unsigned i = 0; i < 16; ++i)
    for (unsigned original = 0; original < 2; ++original) {
      receiver = calls = 0;
      c.entries = DIRECT_RECEIVER ? (void *)entries[i] : (void *)entries;
      const uint64_t value = original ? original_first_slot(&c, i)
                                     : recovered_first_slot(&c, i);
      if (value != (entries[i] ? UINT64_C(0xA12345678B987654) : 0) ||
          receiver != (uintptr_t)entries[i] || calls != (entries[i] != 0))
        return 1;
    }
  return 0;
}
