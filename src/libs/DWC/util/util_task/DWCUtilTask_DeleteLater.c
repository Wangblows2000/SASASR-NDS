/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sLists_util_task[];
s32 DWCUtilStack_Push();

void DWCUtilTask_DeleteLater(s32 p0, s32 p1) {
    DWCUtilStack_Push(*(u32 *)((u8 *)(*(u32 *)sLists_util_task + ((s32)p0 << 6)) + 0x4), p1, *(u32 *)sLists_util_task);
}

#pragma thumb reset
