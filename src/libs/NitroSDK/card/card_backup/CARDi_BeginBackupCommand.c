/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_ReferSymbol();
s32 CARD_CheckEnabled();
s32 CARDi_GetAccessLevel();
s32 OS_Terminate();
extern u8 cardi_common[];
s32 CARDi_WaitTask();

void CARDi_BeginBackupCommand(s32 p0, s32 p1, s32 p2) {
    OSi_ReferSymbol(0x2000c6c);
    CARD_CheckEnabled();
    s32 t0 = CARDi_GetAccessLevel();
    if ((s32)p0 != (t0 & (s32)p0)) {
        OS_Terminate((t0 & (s32)p0));
    }
    CARDi_WaitTask(cardi_common, 1, p1, p2);
}

#pragma thumb reset
