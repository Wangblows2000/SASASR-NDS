/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dFindBinaryBlock();
s32 NNS_G2dUnpackNCE();

s32 NNS_G2dGetUnpackedCellBank(s32 p0, u8 *p1) {
    s32 t0 = NNS_G2dFindBinaryBlock(p0, 0x4345424b);
    if (t0 != 0) {
        NNS_G2dUnpackNCE((t0 + 0x8));
        *(u32 *)p1 = (t0 + 0x8);
        return 1;
    }
    *(u32 *)p1 = 0;
    return 0;
}

#pragma thumb reset
