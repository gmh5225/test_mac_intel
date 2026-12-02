#include "MCInst.h"
#include "SStream.h"
#include "arch/X86/X86FeatureExtension.h"
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>

typedef bool (*printer)(MCInst *, SStream *, bool);

int main(int argc, char **argv)
{
	if (argc != 3)
		return 2;
	void *libraries[2];
	printer functions[2];
	for (unsigned i = 0; i < 2; ++i) {
		libraries[i] = dlopen(argv[i + 1], RTLD_NOW | RTLD_LOCAL);
		if (!libraries[i])
			return 2;
		*(void **)(&functions[i]) =
			dlsym(libraries[i], "measure_feature_entry");
		if (!functions[i])
			return 2;
	}
	unsigned long long compared = 0;
	for (unsigned poison = 0; poison < 16; ++poison) {
		for (unsigned opcode = 0; opcode < X86_FEATURE_OPCODE_BASE;
		     ++opcode) {
			MCInst initial;
			memset(&initial, poison * 17, sizeof(initial));
			initial.Opcode = opcode;
			initial.csh = NULL;
			initial.flat_insn = NULL;
			for (unsigned att = 0; att < 2; ++att) {
				for (unsigned library = 0; library < 2; ++library) {
					MCInst actual;
					memcpy(&actual, &initial, sizeof(actual));
					if (functions[library](&actual, NULL, att) ||
					    memcmp(&actual, &initial, sizeof(actual))) {
						fprintf(stderr, "Feature boundary changed: %u %u %u\n",
							opcode, att, library);
						return 1;
					}
				}
				++compared;
			}
		}
	}
	printf("%llu ordinary-opcode full states preserved with NULL dependent objects\n", compared);
	for (unsigned i = 0; i < 2; ++i)
		dlclose(libraries[i]);
	return 0;
}
