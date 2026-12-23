/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GX_ResetBankForSubBGExtPltt();
extern u8 sExtPlttLoad_gx_load2d[];

void GXS_BeginLoadBGExtPltt(void) {
    s32 t0 = GX_ResetBankForSubBGExtPltt();
    *(u32 *)sExtPlttLoad_gx_load2d = t0;
}

#pragma thumb reset
