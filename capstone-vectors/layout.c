#include "MCInst.h"
#include <stddef.h>
#include <stdio.h>
int main(void) {
	printf("%zu %zu %zu %zu %zu %zu\n", sizeof(MCInst), offsetof(MCInst, MRI), offsetof(MCInst, wasm_data), offsetof(MCInst, hppa_ext), offsetof(MCInst, evm_data), offsetof(MCInst, MAI)); return 0;
}
