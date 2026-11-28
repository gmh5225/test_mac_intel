#include "cs_priv.h"
#include <stddef.h>
#include <stdio.h>
int main(void)
{
    printf("%zu %zu %zu %zu %zu %zu %zu %zu", sizeof(cs_struct),
           offsetof(cs_struct, arch), offsetof(cs_struct, mode), offsetof(cs_struct, detail_opt),
           offsetof(cs_struct, no_text), offsetof(cs_struct, skipdata_size),
           offsetof(cs_struct, skipdata_setup), offsetof(cs_struct, reg_access));
#ifdef CS_X86_ITERATOR_ROUTES
    printf(" %zu", offsetof(cs_struct, iter_route));
#endif
    putchar('\n');
    return 0;
}
