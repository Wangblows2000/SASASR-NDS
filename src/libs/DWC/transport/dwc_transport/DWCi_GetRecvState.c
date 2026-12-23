/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTransWork_dwc_transport[];

s32 DWCi_GetRecvState(s32 p0) {
    return *(u8 *)((u8 *)(*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38)) + 0x1d);
}

#pragma thumb reset
