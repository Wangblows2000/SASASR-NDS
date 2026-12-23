/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGXState[];
s32 GX_VRAMCNT_SetLCDC_();

s32 resetBankForX_(u8 *p0) {
    s32 t0 = *(u16 *)p0;
    *(u16 *)p0 = 0;
    s32 t1 = (*(u16 *)gGXState | t0);
    *(u16 *)gGXState = t1;
    GX_VRAMCNT_SetLCDC_(t0, t1);
    return t0;
}

#pragma thumb reset
