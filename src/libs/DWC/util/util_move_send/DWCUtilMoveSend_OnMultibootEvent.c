// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilConfig_EraseAll();
extern u8 sResult_util_move_send[];
s32 DWCUtilSound_StopSe();
s32 DWCUtilSound_PlaySe();
s32 DWCUtilChildSender_SetCallback();
s32 DWCUtilChildSender_RequestStop();
void DWCUtilMoveSend_StartFadeOut();
s32 DWCUtil_SetState();

void DWCUtilMoveSend_OnMultibootEvent(s32 p0) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 2) {
        DWCUtilConfig_EraseAll();
        *(u8 *)sResult_util_move_send = 1;
        DWCUtilSound_StopSe(sResult_util_move_send, 1);
        v0 = 0x10;
    } else {
        s32 v1;
        if (v0 == 3) {
            v1 = 2;
        } else {
            v1 = 0;
        }
        *(u8 *)sResult_util_move_send = v1;
        DWCUtilSound_StopSe(sResult_util_move_send, v1);
        v0 = 0x12;
    }
    DWCUtilSound_PlaySe(v0);
    DWCUtilChildSender_SetCallback(0);
    DWCUtilChildSender_RequestStop();
    DWCUtil_SetState((u32)DWCUtilMoveSend_StartFadeOut);
}

#pragma thumb reset
