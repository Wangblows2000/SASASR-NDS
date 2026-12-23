/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sStatics_natneg[];
s32 ArrayFree();

void NNFreeNegotiateList(void) {
    s32 t0 = *(u32 *)sStatics_natneg;
    if (t0 != 0) {
        ArrayFree(t0);
        *(u32 *)sStatics_natneg = 0;
    }
}

#pragma thumb reset
