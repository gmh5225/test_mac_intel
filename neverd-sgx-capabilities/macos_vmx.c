/* Query the Intel Hypervisor framework using a process-owned empty VM. */
#include <Hypervisor/hv.h>
#include <Hypervisor/hv_vmx.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/sysctl.h>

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
  puts("}");
  return created == HV_SUCCESS && hv_vm_destroy() != HV_SUCCESS;
}
