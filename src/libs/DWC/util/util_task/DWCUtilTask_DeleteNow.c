/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilHeap_FreeAndClear();
s32 DWCUtilList_Remove();
extern u8 sLists_util_task[];
s32 DWCUtilStack_Push();

void DWCUtilTask_DeleteNow(s32 p0, u8 *p1) {
    if (*(u8 *)((u8 *)p1 + 0x11) != 0) {
        DWCUtilHeap_FreeAndClear(((u8 *)p1 + 0xc));
    }
    DWCUtilList_Remove(p1);
    DWCUtilStack_Push(*(u32 *)((u8 *)*(u32 *)sLists_util_task + ((s32)p0 << 6)), p1);
}

#pragma thumb reset
