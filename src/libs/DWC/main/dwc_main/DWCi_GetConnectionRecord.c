/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sConnectionRecords_dwc_main[];

s32 DWCi_GetConnectionRecord(s32 p0) {
    return ((s32)sConnectionRecords_dwc_main + ((s32)p0 << 3));
}

#pragma thumb reset
