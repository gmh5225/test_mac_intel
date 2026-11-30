/* Read Intel's device discovery results before attempting a signed hardware ECALL. */
#include <sgx_capable.h>
#include <stdio.h>

int main(void) {
    sgx_device_status_t device = SGX_DISABLED;
    int capable = 0;
    const sgx_status_t get_status = sgx_cap_get_status(&device);
    const sgx_status_t is_capable = sgx_is_capable(&capable);
    printf("{\"get_status_rc\":%u,\"device_status\":", (unsigned)get_status);
    if (get_status == SGX_SUCCESS)
        printf("%u", (unsigned)device);
    else
        fputs("null", stdout);
    printf(",\"is_capable_rc\":%u,\"capable\":", (unsigned)is_capable);
    if (is_capable == SGX_SUCCESS)
        printf("%d", capable);
    else
        fputs("null", stdout);
    puts("}");
    return 0;
}
