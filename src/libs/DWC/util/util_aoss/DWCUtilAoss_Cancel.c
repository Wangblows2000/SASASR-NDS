/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilSound_StopSe();
s32 DWCUtilSound_PlaySe();
extern u8 sWork_util_aoss[];
void DWCUtilAoss_BeginClose();
s32 DWCUtil_SetState();

void DWCUtilAoss_Cancel(void) {
    DWCUtilSound_StopSe();
    DWCUtilSound_PlaySe(7);
    *(u8 *)sWork_util_aoss = 0;
    DWCUtil_SetState((u32)DWCUtilAoss_BeginClose, 0);
}

#pragma thumb reset
