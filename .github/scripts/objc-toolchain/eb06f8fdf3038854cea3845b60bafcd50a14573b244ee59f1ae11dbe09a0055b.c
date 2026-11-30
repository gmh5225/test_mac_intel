#ifndef __EXCEPTIONS
#error "This source requires -fexceptions for native exception propagation"
#endif
#define _GNU_SOURCE 1
#include <stdint.h>

extern void* objc_retain(void*);

/* neverd.entry: 0x3000 */
int32_t neverd_objc_imp_3000(void* objc_self, void* objc_cmd, int32_t arg0) {
    objc_retain((void*)(uintptr_t)((uintptr_t)objc_self));
    objc_retain((void*)(uintptr_t)((uintptr_t)objc_self));
    return 0x2A;
}
