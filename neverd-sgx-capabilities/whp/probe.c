/* Run one fixed instruction fixture on a fresh, process-owned WHP vCPU. */
#include <windows.h>
#include <winhvplatform.h>

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if !defined(_M_X64) && !defined(__x86_64__)
#error This fixture requires an x64 host.
#endif

extern const unsigned char guest_start[], guest_end[], guest_control[], guest_btf[], guest_rsm[];
extern const unsigned char btf_read_initial[], btf_write_toggle[], btf_read_toggle[];
extern const unsigned char btf_write_restore[], btf_read_restore[];

enum { Page = 4096, Code = 4 * Page, MemorySize = Code + Page };

static void require_ok(HRESULT result, const char *operation) {
  if (FAILED(result)) {
    fprintf(stderr, "%s failed with HRESULT 0x%08lx\n", operation, (unsigned long)result);
    exit(2);
  }
}

static uint64_t guest_pc(const unsigned char *symbol) {
  return Code + (uintptr_t)symbol - (uintptr_t)guest_start;
}

static void set_entry(WHV_PARTITION_HANDLE vm, const unsigned char *entry) {
  const WHV_REGISTER_NAME names[] = {WHvX64RegisterCr0, WHvX64RegisterCr3,
      WHvX64RegisterCr4, WHvX64RegisterEfer, WHvX64RegisterRip, WHvX64RegisterRflags,
      WHvX64RegisterCs, WHvX64RegisterSs, WHvX64RegisterDs, WHvX64RegisterEs};
  WHV_REGISTER_VALUE regs[sizeof(names) / sizeof(names[0])] = {0};
  regs[0].Reg64 = 0x80000031u; /* paging, protected mode, NE and ET */
  regs[1].Reg64 = Page;
  regs[2].Reg64 = 0x20;        /* PAE */
  regs[3].Reg64 = 0x500;       /* long mode enabled and active */
  regs[4].Reg64 = guest_pc(entry);
  regs[5].Reg64 = 2;
  for (size_t i = 6; i < sizeof(names) / sizeof(names[0]); ++i) {
    WHV_X64_SEGMENT_REGISTER *seg = &regs[i].Segment;
    seg->Selector = i == 6 ? 8 : 16;
    seg->Limit = UINT32_MAX;
    seg->Present = seg->NonSystemSegment = seg->Granularity = 1;
    seg->SegmentType = i == 6 ? 11 : 3;
    seg->Long = i == 6;
    seg->Default = i != 6;
  }
  require_ok(WHvSetVirtualProcessorRegisters(vm, 0, names, ARRAYSIZE(names), regs),
             "WHvSetVirtualProcessorRegisters");
}

static const char *instruction_at(uint64_t rip) {
  const struct { const unsigned char *symbol; const char *name; } sites[] = {
    {btf_read_initial, "read_initial"}, {btf_write_toggle, "write_toggle"},
    {btf_read_toggle, "read_toggle"}, {btf_write_restore, "write_restore"},
    {btf_read_restore, "read_restore"}, {guest_rsm, "rsm"}};
  for (size_t i = 0; i < ARRAYSIZE(sites); ++i)
    if (rip == guest_pc(sites[i].symbol))
      return sites[i].name;
  return "";
}

static uint64_t msr_pair(uint64_t lo, uint64_t hi) {
  return ((uint64_t)(uint32_t)hi << 32) | (uint32_t)lo;
}

int main(int argc, char **argv) {
  if (argc != 2)
    return 2;
  const unsigned char *entry = NULL;
  if (!strcmp(argv[1], "control")) entry = guest_control;
  if (!strcmp(argv[1], "btf")) entry = guest_btf;
  if (!strcmp(argv[1], "rsm")) entry = guest_rsm;
  if (!entry || guest_pc(guest_end) > MemorySize)
    return 2;

  WHV_PARTITION_HANDLE vm;
  require_ok(WHvCreatePartition(&vm), "WHvCreatePartition");
  const UINT32 cpus = 1;
  WHV_EXTENDED_VM_EXITS exits = {0};
  exits.ExceptionExit = 1;
  const UINT64 exceptions = (1u << 6) | (1u << 13); /* #UD and #GP */
  require_ok(WHvSetPartitionProperty(vm, WHvPartitionPropertyCodeProcessorCount,
                                     &cpus, sizeof(cpus)), "processor count");
  require_ok(WHvSetPartitionProperty(vm, WHvPartitionPropertyCodeExtendedVmExits,
                                     &exits, sizeof(exits)), "exception exits");
  require_ok(WHvSetPartitionProperty(vm, WHvPartitionPropertyCodeExceptionExitBitmap,
                                     &exceptions, sizeof(exceptions)), "exception vectors");
  require_ok(WHvSetupPartition(vm), "WHvSetupPartition");
  unsigned char *mem = VirtualAlloc(NULL, MemorySize, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
  if (!mem) return 2;
  /* Identity map the test page through the guest's own paging structures. */
  *(uint64_t *)(mem + Page) = (2 * Page) | 3;
  *(uint64_t *)(mem + 2 * Page) = (3 * Page) | 3;
  *(uint64_t *)(mem + 3 * Page) = 0x83; /* present, writable, 2 MiB leaf */
  memcpy(mem + Code, guest_start, (size_t)(guest_pc(guest_end) - Code));
  require_ok(WHvMapGpaRange(vm, mem, 0, Code, WHvMapGpaRangeFlagRead | WHvMapGpaRangeFlagWrite),
             "map guest page tables");
  require_ok(WHvMapGpaRange(vm, mem + Code, Code, Page, WHvMapGpaRangeFlagRead | WHvMapGpaRangeFlagExecute),
             "map guest code");
  require_ok(WHvCreateVirtualProcessor(vm, 0, 0), "WHvCreateVirtualProcessor");
  set_entry(vm, entry);
  WHV_RUN_VP_EXIT_CONTEXT ctx = {0};
  require_ok(WHvRunVirtualProcessor(vm, 0, &ctx, sizeof(ctx)), "WHvRunVirtualProcessor");
  const WHV_REGISTER_NAME names[] = {WHvX64RegisterR8, WHvX64RegisterR9, WHvX64RegisterR10,
                                     WHvX64RegisterR11, WHvX64RegisterRax, WHvX64RegisterRdx,
                                     WHvX64RegisterRcx, WHvX64RegisterR14};
  WHV_REGISTER_VALUE regs[ARRAYSIZE(names)] = {0};
  require_ok(WHvGetVirtualProcessorRegisters(vm, 0, names, ARRAYSIZE(names), regs),
             "WHvGetVirtualProcessorRegisters");
  const uint64_t rip = ctx.VpContext.Rip;
  printf("{\"case\":\"%s\",\"exit\":%u,\"long_mode\":%s,\"cpl\":%u,"
         "\"rip\":\"0x%" PRIx64 "\"",
         argv[1], (unsigned)ctx.ExitReason, ctx.VpContext.ExecutionState.EferLma ? "true" : "false",
         (unsigned)ctx.VpContext.ExecutionState.Cpl, rip);
  if (entry == guest_control)
    printf(",\"r8\":\"0x%" PRIx64 "\"", (uint64_t)regs[0].Reg64);
  if (entry == guest_btf) {
    printf(",\"rcx\":\"0x%" PRIx64 "\"", (uint64_t)regs[6].Reg64);
    if (ctx.ExitReason == WHvRunVpExitReasonX64Halt)
      printf(",\"initial\":\"0x%" PRIx64 "\",\"toggled\":\"0x%" PRIx64 "\","
             "\"restored\":\"0x%" PRIx64 "\",\"completion_marker\":\"0x%" PRIx64 "\"",
             msr_pair(regs[0].Reg64, regs[1].Reg64), msr_pair(regs[2].Reg64, regs[3].Reg64),
             msr_pair(regs[4].Reg64, regs[5].Reg64), (uint64_t)regs[7].Reg64);
  }
  /* WHP's HLT exit can already point at the next, unexecuted instruction. */
  if (ctx.ExitReason == WHvRunVpExitReasonException || ctx.ExitReason == WHvRunVpExitReasonX64MsrAccess) {
    printf(",\"site\":\"%s\"", instruction_at(rip));
    if (rip >= Code && rip < guest_pc(guest_end) - 1)
      printf(",\"site_bytes\":\"%02x%02x\"", (unsigned)mem[rip], (unsigned)mem[rip + 1]);
  }
  if (ctx.ExitReason == WHvRunVpExitReasonException) {
    printf(",\"vector\":%u", (unsigned)ctx.VpException.ExceptionType);
    if (ctx.VpException.ExceptionInfo.ErrorCodeValid)
      printf(",\"error_code\":%u", (unsigned)ctx.VpException.ErrorCode);
  }
  if (ctx.ExitReason == WHvRunVpExitReasonX64MsrAccess)
    printf(",\"msr_exit\":%u", (unsigned)ctx.MsrAccess.MsrNumber);
  puts("}");
  require_ok(WHvDeleteVirtualProcessor(vm, 0), "WHvDeleteVirtualProcessor");
  require_ok(WHvDeletePartition(vm), "WHvDeletePartition");
  return VirtualFree(mem, 0, MEM_RELEASE) ? 0 : 2;
}
