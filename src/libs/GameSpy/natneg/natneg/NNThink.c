#include <nitro/types.h>

#pragma thumb on

extern void *sStatics_natneg;
s32 ArrayLength(void *list);
void *ArrayNth(void *list, s32 i);
void NegotiateThink(void *p);

void NNThink(void) {
    s32 i;
    if (sStatics_natneg == 0 || ArrayLength(sStatics_natneg) == 0) {
        NegotiateThink(0);
        return;
    }
    for (i = ArrayLength(sStatics_natneg) - 1; i >= 0; i--) {
        NegotiateThink(ArrayNth(sStatics_natneg, i));
    }
}

#pragma thumb reset
