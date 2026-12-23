/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sConnections_dwc_main[];

s32 DWCi_GetConnectionEntry(s32 p0) {
    return ((s32)sConnections_dwc_main + ((s32)p0 << 2));
}

#pragma thumb reset
