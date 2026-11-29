/* Intel Hypervisor.framework guest controls for branch single-step and RSM in ordinary long mode. */
#include <Hypervisor/hv.h>
#include <Hypervisor/hv_vmx.h>
#include <inttypes.h>
#include <mach/mach_time.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { Page = 4096, Code = 4 * Page };
/* NOP; JMP over UD2 to HLT; RSM; HLT. */
static const uint8_t instructions[] = {0x90, 0xeb, 0x02, 0x0f, 0x0b, 0xf4, 0x0f, 0xaa, 0xf4};

static void checked(hv_return_t status, const char *op) {
  if (status != HV_SUCCESS) {
    fprintf(stderr, "%s returned 0x%x\n", op, (unsigned)status);
    exit(2);
  }
}

static void write_field(hv_vcpuid_t cpu, uint32_t field, uint64_t value) {
  hv_return_t status = hv_vmx_vcpu_write_vmcs(cpu, field, value);
  if (status != HV_SUCCESS) {
    fprintf(stderr, "VMCS field 0x%x value 0x%" PRIx64 "\n", field, value);
    checked(status, "hv_vmx_vcpu_write_vmcs");
  }
}

static uint64_t read_field(hv_vcpuid_t cpu, uint32_t field) {
  uint64_t value;
  checked(hv_vmx_vcpu_read_vmcs(cpu, field, &value), "hv_vmx_vcpu_read_vmcs");
  return value;
}

static uint64_t capability(hv_vmx_capability_t key) {
  uint64_t mask;
  checked(hv_vmx_read_capability(key, &mask), "hv_vmx_read_capability");
  return mask;
}

static void controls(hv_vcpuid_t cpu, uint32_t field, uint32_t required, uint32_t forbidden) {
  uint64_t zero_mask, one_mask;
  checked(hv_vmx_vcpu_get_cap_write_vmcs(cpu, field, &zero_mask, &one_mask), "guest VMCS control capabilities");
  if ((required & one_mask) != required) {
    fprintf(stderr, "Unavailable VMX controls at field 0x%x, allowed-one mask 0x%" PRIx64 "\n", field, one_mask);
    exit(2);
  }
  const uint64_t cfg = (read_field(cpu, field) | required) & ~(uint64_t)forbidden;
  write_field(cpu, field, cfg);
  if (read_field(cpu, field) != cfg) {
    fprintf(stderr, "VMCS field 0x%x did not retain 0x%" PRIx64 "\n", field, cfg);
    exit(2);
  }
}

static void configure(hv_vcpuid_t cpu, uint64_t pc, uint64_t btf) {
  checked(hv_vcpu_enable_managed_msr(cpu, HV_MSR_IA32_KERNEL_GS_BASE, true), "manage guest kernel GS");
  checked(hv_vcpu_set_msr_access(cpu, HV_MSR_IA32_KERNEL_GS_BASE, HV_MSR_NONE), "guest kernel GS access");
  checked(hv_vcpu_write_msr(cpu, HV_MSR_IA32_KERNEL_GS_BASE, 0), "guest kernel GS base");
  controls(cpu, VMCS_CTRL_PIN_BASED, PIN_BASED_INTR | PIN_BASED_NMI, 0);
  controls(cpu, VMCS_CTRL_CPU_BASED, CPU_BASED_SECONDARY_CTLS | CPU_BASED_HLT |
           CPU_BASED_CR8_LOAD | CPU_BASED_CR8_STORE, CPU_BASED_MTF | CPU_BASED_TPR_SHADOW);
  controls(cpu, VMCS_CTRL_CPU_BASED2, CPU_BASED2_EPT, 0);
  controls(cpu, VMCS_CTRL_VMENTRY_CONTROLS,
           VMENTRY_GUEST_IA32E | VMENTRY_LOAD_EFER | VMENTRY_LOAD_DBG_CONTROLS, VMENTRY_SMM);

  write_field(cpu, VMCS_GUEST_CR0, 0x80000031u | capability(HV_VMX_CAP_CR0_FIXED0));
  write_field(cpu, VMCS_GUEST_CR4, 0x20u | capability(HV_VMX_CAP_CR4_FIXED0));
  write_field(cpu, VMCS_GUEST_CR3, Page);
  write_field(cpu, VMCS_GUEST_IA32_EFER, 0x500);
  write_field(cpu, VMCS_CTRL_EXC_BITMAP, UINT32_MAX);
  write_field(cpu, VMCS_CTRL_PF_ERROR_MASK, 0);
  write_field(cpu, VMCS_CTRL_PF_ERROR_MATCH, 0);
  write_field(cpu, VMCS_CTRL_VMENTRY_IRQ_INFO, 0);
  write_field(cpu, VMCS_CTRL_CR3_COUNT, 0);
  write_field(cpu, VMCS_CTRL_TPR_THRESHOLD, 0);
  write_field(cpu, VMCS_GUEST_ACTIVITY_STATE, 0);
  write_field(cpu, VMCS_GUEST_INTERRUPTIBILITY, 0);
  write_field(cpu, VMCS_GUEST_DEBUG_EXC, 0);
  write_field(cpu, VMCS_GUEST_DR7, 0x400);
  write_field(cpu, VMCS_GUEST_GDTR_BASE, 0);
  write_field(cpu, VMCS_GUEST_GDTR_LIMIT, 0);
  write_field(cpu, VMCS_GUEST_IDTR_BASE, 0);
  write_field(cpu, VMCS_GUEST_IDTR_LIMIT, 0);
  write_field(cpu, VMCS_GUEST_LDTR, 0);
  write_field(cpu, VMCS_GUEST_LDTR_BASE, 0);
  write_field(cpu, VMCS_GUEST_LDTR_LIMIT, 0);
  write_field(cpu, VMCS_GUEST_LDTR_AR, 0x10000);
  write_field(cpu, VMCS_GUEST_TR, 0x28);
  write_field(cpu, VMCS_GUEST_TR_BASE, 0);
  write_field(cpu, VMCS_GUEST_TR_LIMIT, 0x67);
  write_field(cpu, VMCS_GUEST_TR_AR, 0x8b);
  /* The VMCS fields for ES, CS, SS, DS, FS and GS have a stride of two. */
  for (unsigned n = 0; n < 6; ++n) {
    write_field(cpu, VMCS_GUEST_ES + 2 * n, n == 1 ? 8 : 16);
    write_field(cpu, VMCS_GUEST_ES_BASE + 2 * n, 0);
    write_field(cpu, VMCS_GUEST_ES_LIMIT + 2 * n, UINT32_MAX);
    write_field(cpu, VMCS_GUEST_ES_AR + 2 * n, n == 1 ? 0xa09b : 0xc093);
  }
  write_field(cpu, VMCS_GUEST_RIP, pc);
  write_field(cpu, VMCS_GUEST_RSP, Page - 16);
  write_field(cpu, VMCS_GUEST_RFLAGS, 0x102);
  write_field(cpu, VMCS_GUEST_IA32_DEBUGCTL, btf);
}

int main(int argc, char **argv) {
  if (argc != 2) return 2;
  const int rsm = !strcmp(argv[1], "rsm");
  const uint64_t btf = !strcmp(argv[1], "step") ? 0 : 2;
  if (!rsm && btf && strcmp(argv[1], "branch")) return 2;
  const uint64_t entry = Code + (rsm ? 6 : 0);
  void *backing = NULL;
  if (posix_memalign(&backing, Page, Code + Page)) return 2;
  uint8_t *memory = backing;
  memset(memory, 0, Code + Page);
  *(uint64_t *)(memory + Page) = (2 * Page) | 3;
  *(uint64_t *)(memory + 2 * Page) = (3 * Page) | 3;
  *(uint64_t *)(memory + 3 * Page) = 0x83;
  memcpy(memory + Code, instructions, sizeof(instructions));

  checked(hv_vm_create(HV_VM_DEFAULT), "hv_vm_create");
  checked(hv_vm_map(memory, 0, Code, HV_MEMORY_READ | HV_MEMORY_WRITE), "map private page tables");
  checked(hv_vm_map(memory + Code, Code, Page, HV_MEMORY_READ | HV_MEMORY_EXEC), "map guest code");
  hv_vcpuid_t cpu;
  checked(hv_vcpu_create(&cpu, HV_VCPU_DEFAULT), "hv_vcpu_create");
  configure(cpu, entry, btf);
  const uint64_t start_flags = read_field(cpu, VMCS_GUEST_RFLAGS);
  const uint64_t start_debugctl = read_field(cpu, VMCS_GUEST_IA32_DEBUGCTL);
  const uint64_t entry_ctls = read_field(cpu, VMCS_CTRL_VMENTRY_CONTROLS);
  mach_timebase_info_data_t tb;
  if (mach_timebase_info(&tb) != KERN_SUCCESS || !tb.numer || !tb.denom) return 2;
  const uint64_t end = mach_absolute_time() + UINT64_C(1000000000) * tb.denom / tb.numer;
  uint64_t reason;
  do {
    if (mach_absolute_time() >= end) return 2;
    checked(hv_vcpu_run_until(cpu, end), "hv_vcpu_run_until");
    reason = read_field(cpu, VMCS_RO_EXIT_REASON);
  } while (reason == 1); /* External interrupt before the guest result. */
  const uint64_t rip = read_field(cpu, VMCS_GUEST_RIP);
  printf("{\"case\":\"%s\",\"entry\":\"0x%" PRIx64 "\",\"rflags\":\"0x%" PRIx64 "\","
         "\"debugctl\":\"0x%" PRIx64 "\",\"entry_controls\":\"0x%" PRIx64 "\","
         "\"exit\":%" PRIu64 ",\"rip\":\"0x%" PRIx64 "\"",
         argv[1], entry, start_flags, start_debugctl, entry_ctls, reason, rip);
  if (reason == 0) { /* VM-exit due to exception or NMI. */
    const uint64_t info = read_field(cpu, VMCS_RO_VMEXIT_IRQ_INFO);
    printf(",\"interrupt_info\":\"0x%" PRIx64 "\",\"qualification\":\"0x%" PRIx64 "\"",
           info, read_field(cpu, VMCS_RO_EXIT_QUALIFIC));
    if (info & (UINT64_C(1) << 11))
      printf(",\"error_code\":%" PRIu64, read_field(cpu, VMCS_RO_VMEXIT_IRQ_ERROR));
  }
  if (rip >= Code && rip < Code + sizeof(instructions) - 1)
    printf(",\"bytes_at_rip\":\"%02x%02x\"", (unsigned)memory[rip], (unsigned)memory[rip + 1]);
  puts("}");
  checked(hv_vcpu_destroy(cpu), "hv_vcpu_destroy");
  checked(hv_vm_destroy(), "hv_vm_destroy");
  free(memory);
  return 0;
}
