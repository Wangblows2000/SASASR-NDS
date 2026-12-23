/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 OS_Terminate();
s32 OS_GetLockID();
s32 CARD_LockRom();
s32 OS_SetIrqMask();
s32 OS_ResetRequestIrqMask();
s32 MI_StopAllDma();
s32 OSi_SendToPxi();
s32 OSi_DoResetSystem();

void OS_ResetSystem(s32 p0) {
    s32 t0 = *(u16 *)0x2fffc40;
    if (t0 == 2) {
        OS_Terminate(t0, 0x2fffc40);
    }
    s32 t1 = OS_GetLockID();
    CARD_LockRom(((u32)(t1 << 0x10) >> 0x10));
    OS_SetIrqMask(0x40000);
    OS_ResetRequestIrqMask(-1);
    MI_StopAllDma();
    *(u32 *)0x2fffc20 = p0;
    OSi_SendToPxi(0x10, 0x2fffc20);
    OSi_DoResetSystem();
}
