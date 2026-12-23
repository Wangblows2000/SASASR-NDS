#include <nitro/types.h>
extern u16 gGXState;
void GX_VRAMCNT_SetLCDC_(s32 mask);
#pragma thumb on
void GX_SetBankForLCDC(s32 mask) {
    gGXState |= (u16)mask;
    GX_VRAMCNT_SetLCDC_(mask);
}
#pragma thumb reset
