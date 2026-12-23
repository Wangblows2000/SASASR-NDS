// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilAoss_HandleInput();
s32 DWCUtilAoss_unk_02081a4c();
s32 DWCUtilAoss_CheckResult();
extern u8 sWork_util_aoss[];
s32 DWCUtilSound_StopSe();
void DWCUtilAoss_BeginClose();
s32 DWCUtil_SetState();

void DWCUtilAoss_WaitAfterSuccess(void) {
    DWCUtilAoss_HandleInput();
    DWCUtilAoss_unk_02081a4c();
    DWCUtilAoss_CheckResult();
    *(u16 *)((u8 *)sWork_util_aoss + 0x2) = (*(u16 *)((u8 *)sWork_util_aoss + 0x2) + 0x1);
    s32 t0 = *(u16 *)((u8 *)sWork_util_aoss + 0x2);
    if ((u32)t0 >= (u32)0x438) {
        DWCUtilSound_StopSe(0x438, t0);
        DWCUtil_SetState((u32)DWCUtilAoss_BeginClose);
    }
}

#pragma thumb reset
