/* Copyright (C) 2026 NeverD contributors. SPDX-License-Identifier: AGPL-3.0-only
 * Source: https://github.com/NeverSight/NeverD. See LICENSE and NOTICE. */

struct object { uintptr_t *vtable; uint64_t payload; };
struct container { uint64_t unused; struct object **entries; };
extern uint64_t original_indexed_tail(void *, uint64_t);
static uint64_t calls;
static uintptr_t receiver;
static uint64_t callback_a(uintptr_t p, uint64_t index) {
  struct object *o = (struct object *)p;
  ++calls;
  receiver = p;
  const uint64_t value = o->payload + index * 17;
  o->payload += 1;
  return value ^ UINT64_C(0xA5A55A5A12345678);
}
static uint64_t callback_b(uintptr_t p, uint64_t index) {
  struct object *o = (struct object *)p;
  ++calls;
  receiver = p;
  const uint64_t value = o->payload + index * 17;
  o->payload += 2;
  return value ^ UINT64_C(0x5A5AA5A887654321);
}
int main(void) {
  uintptr_t tables[2][6] = {{0}, {0}};
  tables[0][5] = (uintptr_t)&callback_a;
  tables[1][5] = (uintptr_t)&callback_b;
  struct object objects[16];
  struct object *entries[16];
  for (unsigned i = 0; i < 16; ++i) {
    objects[i].vtable = tables[i & 1];
    entries[i] = &objects[i];
  }
  struct container c = {0, entries};
  for (uint64_t round = 0; round < 7; ++round) {
    for (uint64_t i = 0; i < 16; ++i) {
      const uint64_t initial = UINT64_C(0xFEDCBA9876543210) * round + i;
      const uint64_t salt = (i & 1) ? UINT64_C(0x5A5AA5A887654321)
                                   : UINT64_C(0xA5A55A5A12345678);
      const uint64_t expected = (initial + i * 17) ^ salt;
      for (unsigned original = 0; original < 2; ++original) {
        objects[i].payload = initial;
        calls = receiver = 0;
        const uint64_t result = original ? original_indexed_tail(&c, i)
                                         : tail_indexed_virtual(&c, i);
        if (result != expected || calls != 1 ||
            receiver != (uintptr_t)&objects[i] ||
            objects[i].payload != initial + 1 + (i & 1))
          return 1;
      }
    }
  }
  return 0;
}
