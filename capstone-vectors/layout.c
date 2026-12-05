#include "cs_priv.h"
#include <stddef.h>
#include <stdio.h>
int main(void) {
    printf("%zu %zu %zu %zu %zu\n", sizeof(cs_struct), offsetof(cs_struct, insn_map_size),
           offsetof(cs_struct, skipdata_size), offsetof(cs_struct, skipdata_setup),
           offsetof(cs_struct, regsize_map));
    return 0;
}
