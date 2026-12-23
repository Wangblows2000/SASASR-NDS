/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPool_util_message[];
s32 DWCUtilHeap_FreeAndClear();

void DWCUtilMessage_Shutdown(void) {
    DWCUtilHeap_FreeAndClear(sPool_util_message);
}

#pragma thumb reset
