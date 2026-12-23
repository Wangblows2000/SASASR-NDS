// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/util/util_move_wait.h"
#include "libs/DWC/util/util_child_sender.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_sound.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void DWCUtilMoveWait_Init(void) {
    DWCUtilChildSender_Start((void *)(u32)DWCUtilMoveWait_OnMultibootEvent);
    *(u8 *)sResult_util_move_wait = 0;
    ((s32 (*)())DWCUtilMoveWait_LoadGraphics)(sResult_util_move_wait, 0);
    DWCUtil_DrawMessage(0x1c);
    DWCUtilIcon_Create(0);
    DWCUtilSound_PlaySe(0xb);
    DWCUtil_SetState((u32)DWCUtilMoveWait_StartFadeIn);
}

#pragma thumb reset
