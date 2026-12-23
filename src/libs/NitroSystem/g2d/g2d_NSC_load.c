#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_NSC_load.h"
#include "libs/NitroSystem/g2d/g2d_Load.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 NNS_G2dGetUnpackedScreenData(s32 p0, u8 *p1) {
    s32 t0 = (s32)NNS_G2dFindBinaryBlock((NNSG2dBinaryFileHeader *)p0, 0x5343524e);
    if (t0 != 0) {
        *(u32 *)p1 = (t0 + 0x8);
        return 1;
    }
    *(u32 *)p1 = 0;
    return 0;
}

#pragma thumb reset
