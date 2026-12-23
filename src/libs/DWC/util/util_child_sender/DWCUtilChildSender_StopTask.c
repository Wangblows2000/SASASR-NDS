/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_ParentRequestEnd();
extern u8 sWork_util_child_sender[];
s32 DWCUtilTask_DeleteLater();

void DWCUtilChildSender_StopTask(s32 p0) {
    s32 t0 = DWCi_MOV_ParentRequestEnd();
    if (t0 != 0) {
        *(u8 *)((u8 *)*(u32 *)sWork_util_child_sender + 0x1e2a1) = 1;
        DWCUtilTask_DeleteLater(0, p0, 1);
    }
}

#pragma thumb reset
