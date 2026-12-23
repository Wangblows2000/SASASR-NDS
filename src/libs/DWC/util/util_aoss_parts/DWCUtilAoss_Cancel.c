#include <nitro/types.h>
#include "libs/DWC/util/util_aoss.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_sound.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void DWCUtilAoss_Cancel(void) {
    DWCUtilSound_StopSe();
    DWCUtilSound_PlaySe(7);
    *(u8 *)sWork_util_aoss = 0;
    ((s32 (*)())DWCUtil_SetState)((u32)DWCUtilAoss_BeginClose, 0);
}

#pragma thumb reset
