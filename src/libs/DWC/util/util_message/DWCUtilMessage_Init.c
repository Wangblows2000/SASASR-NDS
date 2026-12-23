/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_Alloc();
extern u8 sPool_util_message[];
s32 DWCUtilStack_CreateFilled();

void DWCUtilMessage_Init(void) {
    s32 t0 = DWCUtilHeap_Alloc(0x64, 4);
    *(u32 *)sPool_util_message = t0;
    s32 t1 = DWCUtilStack_CreateFilled(8, t0, 0xc);
    *(u32 *)((u8 *)*(u32 *)sPool_util_message + 0x60) = t1;
}

#pragma thumb reset
