/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PM_ForceToPowerOff();
s32 CARDi_SendtoPxi();
s32 MI_StopAllDma();
s32 OS_Terminate();

void CARD_TerminateForPulledOut(void) {
    s32 t0 = ((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf);
    s32 t1 = *(u16 *)0x2ffffa8;
    if (t0 != 0) {
        PM_ForceToPowerOff(t0, t1);
    }
    CARDi_SendtoPxi(1, 1);
    MI_StopAllDma();
    OS_Terminate();
}

#pragma thumb reset
