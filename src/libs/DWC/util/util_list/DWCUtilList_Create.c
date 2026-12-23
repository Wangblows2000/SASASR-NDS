/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Alloc();

void DWCUtilList_Create(void) {
    s32 t0 = DWCUtilHeap_Alloc(0x10, 4);
    *(u32 *)t0 = 0;
    *(u32 *)((u8 *)t0 + 0x4) = (t0 + 0x8);
    *(u32 *)((u8 *)t0 + 0x8) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = 0;
}

#pragma thumb reset
