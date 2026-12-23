/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sBuffer_util_headline[];
s32 DWCUtilHeap_FreeAndClear();

void DWCUtilHeadline_Shutdown(void) {
    DWCUtilHeap_FreeAndClear(sBuffer_util_headline);
}

#pragma thumb reset
