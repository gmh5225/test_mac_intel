#define main all_x86_simple_output_cases
#include "x86_simple_output.c"
#undef main

int main(void)
{
	csh handles[2] = { 0 };
	for (unsigned i = 0; i < 2; ++i)
		if (cs_open(CS_ARCH_X86, CS_MODE_32, &handles[i]) != CS_ERR_OK)
			return 2;
	cs_opt_mnem option = { X86_INS_UD2, "ud2" };
	if (cs_option(handles[1], CS_OPT_MNEMONIC, (size_t)&option))
		return 2;
	for (unsigned iter = 0; iter < 2; ++iter) {
		private_iter = iter ? X86_disasmIterText : X86_disasmIter32;
		for (unsigned d = 0; d < 2; ++d) {
			for (unsigned i = 0; i < 2; ++i)
				if (cs_option(handles[i], CS_OPT_DETAIL,
					      d ? CS_OPT_ON : CS_OPT_OFF))
					return 2;
			if (!check_i386_memory_records(handles))
				return 3;
		}
	}
	for (unsigned i = 0; i < 2; ++i)
		cs_close(&handles[i]);
	return 0;
}
