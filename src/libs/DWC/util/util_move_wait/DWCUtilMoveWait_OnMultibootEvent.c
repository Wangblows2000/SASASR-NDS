/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilSound_StopSe();
extern u8 sResult_util_move_wait[];
s32 DWCUtilSound_PlaySe();
s32 DWCUtilChildSender_SetCallback();
void DWCUtilMoveWait_BeginClose();
s32 DWCUtil_SetState();

void DWCUtilMoveWait_OnMultibootEvent(s32 p0) {
    DWCUtilSound_StopSe();
    s32 v0;
    s32 v1;
    if ((s32)p0 == 0) {
        *(u8 *)sResult_util_move_wait = 1;
        v0 = 0x10;
        v1 = 1;
    } else {
        *(u8 *)sResult_util_move_wait = 2;
        v0 = 0x12;
        v1 = 2;
    }
    DWCUtilSound_PlaySe(v0, v1);
    DWCUtilChildSender_SetCallback(0);
    DWCUtil_SetState((u32)DWCUtilMoveWait_BeginClose);
}

#pragma thumb reset
