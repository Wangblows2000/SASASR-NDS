/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gt2GetConnectionData();

s32 DWCi_GetConnectionAid(void) {
    s32 t0 = gt2GetConnectionData();
    if (t0 != 0) {
        return *(u8 *)((u8 *)t0 + 0x1);
    }
    return 0xff;
}

#pragma thumb reset
