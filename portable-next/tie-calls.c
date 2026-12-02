#include <stdbool.h>
#include <stdio.h>
typedef struct MCInst MCInst;
extern bool __real_MCInst_opIsTied(const MCInst *, unsigned);
extern bool __real_MCInst_opIsTying(const MCInst *, unsigned);
static unsigned long long tied_calls, tying_calls;

bool __wrap_MCInst_opIsTied(const MCInst *inst, unsigned operand)
{
    ++tied_calls;
    return __real_MCInst_opIsTied(inst, operand);
}

bool __wrap_MCInst_opIsTying(const MCInst *inst, unsigned operand)
{
    ++tying_calls;
    return __real_MCInst_opIsTying(inst, operand);
}

__attribute__((destructor)) static void print_counts(void)
{
    fprintf(stderr, "%llu %llu\n", tied_calls, tying_calls);
}
