/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTransWork_dwc_transport[];

s32 DWCi_GetTransConnection(s32 p0) {
    return (*(u32 *)sTransWork_dwc_transport + ((s32)p0 * 0x38));
}

#pragma thumb reset
