/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_BACKUPlReadPages();

void DWCi_BM_GetApInfo(s32 p0) {
    DWCi_BACKUPlReadPages(p0, 0, 3);
}

#pragma thumb reset
