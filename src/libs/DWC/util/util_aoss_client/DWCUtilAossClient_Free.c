/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Free();

void DWCUtilAossClient_Free(void) {
    DWCUtilHeap_Free();
}

#pragma thumb reset
