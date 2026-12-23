/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Alloc();

void DWCUtilRakuRakuClient_Alloc(s32 p0) {
    DWCUtilHeap_Alloc(p0, 0x20);
}

#pragma thumb reset
