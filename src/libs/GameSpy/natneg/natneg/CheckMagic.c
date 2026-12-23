/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 NNMagicData[];
s32 memcmp();

s32 CheckMagic(s32 p0) {
    s32 t0 = memcmp(p0, NNMagicData, 6);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
