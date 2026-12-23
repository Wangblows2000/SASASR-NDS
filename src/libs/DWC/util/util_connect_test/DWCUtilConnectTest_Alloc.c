/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Alloc();

void DWCUtilConnectTest_Alloc(s32 p0, s32 p1) {
    DWCUtilHeap_Alloc(p1, 0x20);
}

#pragma thumb reset
