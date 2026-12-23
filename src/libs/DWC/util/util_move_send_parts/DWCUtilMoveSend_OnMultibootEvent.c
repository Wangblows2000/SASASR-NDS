// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/util/util_move_send.h"
#include "libs/DWC/util/util_child_sender.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_sound.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void DWCUtilMoveSend_OnMultibootEvent(s32 p0) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 2) {
        DWCUtilConfig_EraseAll();
        *(u8 *)sResult_util_move_send = 1;
        ((s32 (*)())DWCUtilSound_StopSe)(sResult_util_move_send, 1);
        v0 = 0x10;
    } else {
        s32 v1;
        if (v0 == 3) {
            v1 = 2;
        } else {
            v1 = 0;
        }
        *(u8 *)sResult_util_move_send = v1;
        ((s32 (*)())DWCUtilSound_StopSe)(sResult_util_move_send, v1);
        v0 = 0x12;
    }
    DWCUtilSound_PlaySe(v0);
    DWCUtilChildSender_SetCallback(0);
    DWCUtilChildSender_RequestStop();
    DWCUtil_SetState((u32)DWCUtilMoveSend_StartFadeOut);
}

#pragma thumb reset
