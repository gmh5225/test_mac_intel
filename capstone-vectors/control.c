#include "cs_priv.h"
#include "arch/X86/X86ScanAdapter.h"
int measured_route(csh h, int force_generic)
{
#ifdef CAPSTONE_X86_PUBLIC_ITER_ENTRY
	cs_struct *handle = (cs_struct *)(uintptr_t)h;
	if (force_generic)
		handle->public_iterator = X86_disasmIterGeneric;
	if (handle->public_iterator == X86_disasmIterGeneric)
		return 0;
	if (handle->public_iterator == X86_disasmIter32)
		return 32;
	if (handle->public_iterator == X86_disasmIterText)
		return 64;
	return -1;
#else
	(void)h;
	(void)force_generic;
	return 0;
#endif
}
