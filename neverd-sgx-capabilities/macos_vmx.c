/* Query the Intel Hypervisor framework using a process-owned empty VM. */
#include <Hypervisor/hv.h>
#include <Hypervisor/hv_vmx.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/sysctl.h>

static int probe_vcpu(void) {
  hv_vcpuid_t cpu;
  hv_return_t created = hv_vcpu_create(&cpu, HV_VCPU_DEFAULT);
  printf(",\"vcpu_create_status\":\"0x%x\"", (unsigned)created);
  if (created != HV_SUCCESS)
    return 1;
  const uint64_t btf = UINT64_C(2);
  uint64_t zero_mask = 0, one_mask = 0, initial = 0;
  hv_return_t entry = hv_vmx_vcpu_get_cap_write_vmcs(cpu, VMCS_CTRL_VMENTRY_CONTROLS,
                                                      &zero_mask, &one_mask);
  printf(",\"vcpu_vmentry_cap_status\":\"0x%x\"", (unsigned)entry);
  if (entry == HV_SUCCESS)
    printf(",\"vcpu_smm_entry_allowed\":%s", (one_mask & VMENTRY_SMM) ? "true" : "false");
  hv_return_t caps = hv_vmx_vcpu_get_cap_write_vmcs(cpu, VMCS_GUEST_IA32_DEBUGCTL,
                                                     &zero_mask, &one_mask);
  hv_return_t first = hv_vmx_vcpu_read_vmcs(cpu, VMCS_GUEST_IA32_DEBUGCTL, &initial);
  printf(",\"debugctl_cap_status\":\"0x%x\",\"debugctl_read_status\":\"0x%x\"",
         (unsigned)caps, (unsigned)first);
  if (caps == HV_SUCCESS)
    printf(",\"debugctl_zero_mask\":\"0x%" PRIx64 "\",\"debugctl_one_mask\":\"0x%" PRIx64 "\"",
           zero_mask, one_mask);
  if (first == HV_SUCCESS)
    printf(",\"debugctl_initial\":\"0x%" PRIx64 "\"", initial);
  int failed = 0;
  if (caps == HV_SUCCESS && first == HV_SUCCESS && (one_mask & btf)) {
    uint64_t observed = 0, restored = 0;
    hv_return_t write = hv_vmx_vcpu_write_vmcs(cpu, VMCS_GUEST_IA32_DEBUGCTL, initial | btf);
    printf(",\"debugctl_requested\":\"0x%" PRIx64 "\",\"debugctl_write_status\":\"0x%x\"",
           initial | btf, (unsigned)write);
    if (write == HV_SUCCESS) {
      hv_return_t read = hv_vmx_vcpu_read_vmcs(cpu, VMCS_GUEST_IA32_DEBUGCTL, &observed);
      hv_return_t undo = hv_vmx_vcpu_write_vmcs(cpu, VMCS_GUEST_IA32_DEBUGCTL, initial);
      hv_return_t confirm = hv_vmx_vcpu_read_vmcs(cpu, VMCS_GUEST_IA32_DEBUGCTL, &restored);
      printf(",\"debugctl_readback_status\":\"0x%x\",\"debugctl_restore_status\":\"0x%x\","
             "\"debugctl_confirm_status\":\"0x%x\"", (unsigned)read, (unsigned)undo, (unsigned)confirm);
      if (read == HV_SUCCESS)
        printf(",\"debugctl_readback\":\"0x%" PRIx64 "\"", observed);
      if (confirm == HV_SUCCESS)
        printf(",\"debugctl_final\":\"0x%" PRIx64 "\"", restored);
      failed = read != HV_SUCCESS || undo != HV_SUCCESS || confirm != HV_SUCCESS || restored != initial;
    }
  }
  return hv_vcpu_destroy(cpu) != HV_SUCCESS || failed;
}

int main(void) {
  int supported = 0;
  size_t size = sizeof(supported);
  if (sysctlbyname("kern.hv_support", &supported, &size, NULL, 0) < 0) {
    perror("kern.hv_support");
    return 1;
  }
  hv_return_t created = hv_vm_create(HV_VM_DEFAULT);
  uint64_t controls = 0;
  hv_return_t queried = hv_vmx_read_capability(HV_VMX_CAP_ENTRY, &controls);
  printf("{\"kern_hv_support\":%d,\"vm_create_status\":\"0x%x\","
         "\"vmx_entry_query_status\":\"0x%x\"", supported, (unsigned)created,
         (unsigned)queried);
  if (queried == HV_SUCCESS) {
    bool smm = ((controls >> 32) & VMENTRY_SMM) != 0;
    printf(",\"vmx_entry_controls\":\"0x%" PRIx64 "\",\"smm_entry_allowed\":%s",
           controls, smm ? "true" : "false");
  }
  int failed = 0;
  if (created == HV_SUCCESS) {
    failed = probe_vcpu();
    if (hv_vm_destroy() != HV_SUCCESS)
      failed = 1;
  }
  puts("}");
  return failed;
}
