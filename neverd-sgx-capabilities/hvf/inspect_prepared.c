/* Diagnostic link substitute for the historical fixture's first guest entry. */
#include <Hypervisor/hv.h>
#include <Hypervisor/hv_vmx.h>
#include <inttypes.h>
#include <mach/mach_time.h>
#include <stdio.h>
#include <stdlib.h>

static uint64_t field(hv_vcpuid_t cpu, uint32_t id) {
  uint64_t value = 0;
  const hv_return_t status = hv_vmx_vcpu_read_vmcs(cpu, id, &value);
  if (status != HV_SUCCESS) {
    fprintf(stderr, "read guest field 0x%x returned 0x%x\n", id, (unsigned)status);
    exit(2);
  }
  return value;
}

hv_return_t inspect_prepared_vcpu(hv_vcpuid_t cpu, uint64_t deadline) {
  const uint64_t now = mach_absolute_time();
  mach_timebase_info_data_t tb;
  if (mach_timebase_info(&tb) != KERN_SUCCESS || !tb.numer || !tb.denom)
    exit(2);
  const uint64_t rip = field(cpu, VMCS_GUEST_RIP);
  const uint64_t flags = field(cpu, VMCS_GUEST_RFLAGS);
  const uint64_t debugctl = field(cpu, VMCS_GUEST_IA32_DEBUGCTL);
  const uint64_t entry = field(cpu, VMCS_CTRL_VMENTRY_CONTROLS);
  const uint64_t efer = field(cpu, VMCS_GUEST_IA32_EFER);
  uint64_t global_entry = 0, zero_mask = 0, one_mask = 0, frequency = 0;
  if (hv_vmx_read_capability(HV_VMX_CAP_ENTRY, &global_entry) != HV_SUCCESS ||
      hv_vmx_vcpu_get_cap_write_vmcs(cpu, VMCS_CTRL_VMENTRY_CONTROLS,
                                     &zero_mask, &one_mask) != HV_SUCCESS)
    exit(2);
  const hv_return_t timer = hv_vmx_read_capability(HV_VMX_CAP_PREEMPTION_TIMER, &frequency);
  printf("{\"phase\":\"before-entry\",\"rip\":%" PRIu64 ",\"rflags\":%" PRIu64
         ",\"debugctl\":%" PRIu64 ",\"efer\":%" PRIu64 ",\"entry_controls\":%" PRIu64
         ",\"entry_global_allowed_one\":%" PRIu64 ",\"entry_vcpu_allowed_one\":%" PRIu64
         ",\"deadline\":%" PRIu64 ",\"observed_time\":%" PRIu64 ",\"timebase_numer\":%u"
         ",\"timebase_denom\":%u,\"timer_query_status\":%u,\"timer_frequency\":%" PRIu64 "}\n",
         rip, flags, debugctl, efer, entry, global_entry >> 32, one_mask,
         deadline, now, tb.numer, tb.denom, (unsigned)timer, frequency);
  fflush(stdout);
  const hv_return_t retire_cpu = hv_vcpu_destroy(cpu);
  const hv_return_t retire_vm = hv_vm_destroy();
  printf("{\"phase\":\"teardown\",\"vcpu_status\":%u,\"vm_status\":%u}\n",
         (unsigned)retire_cpu, (unsigned)retire_vm);
  exit(retire_cpu == HV_SUCCESS && retire_vm == HV_SUCCESS ? 0 : 2);
}
