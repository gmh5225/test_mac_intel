#include "MCInstrDesc.h"
#include <stdio.h>
int main(void)
{
	MCOperandInfo op = {0};
	MCInstrDesc desc = {1, &op};
	for (unsigned bits = 0; bits <= UINT16_MAX; ++bits) {
		op.Constraints = bits;
		for (unsigned i = 0; i < 2; ++i) {
			MCOI_OperandConstraint k = (MCOI_OperandConstraint)i;
			int expected = (bits & (1u << i)) ? (int)((bits >> (4 + 4 * i)) & 15) : -1;
			if (MCOperandInfo_getOperandConstraint(&desc, 0, k) != expected ||
			    MCOperandInfo_getOperandConstraint(&desc, 1, k) != -1 ||
			    MCOperandInfo_getConstraint(&op, k) != expected) {
				fprintf(stderr, "bits=%u constraint=%u expected=%d\n", bits, i, expected);
				return 1;
			}
		}
	}
	puts("131072");
	return 0;
}
