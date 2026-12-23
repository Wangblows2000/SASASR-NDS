/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Free();

void DWCUtilConnectTest_Free(s32 p0, s32 p1) {
    DWCUtilHeap_Free(p1, p1);
}

#pragma thumb reset
