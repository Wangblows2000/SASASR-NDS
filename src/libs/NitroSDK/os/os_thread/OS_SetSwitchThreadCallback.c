/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 OSi_SystemCallbackInSwitchThread[];
s32 OS_RestoreInterrupts();

s32 OS_SetSwitchThreadCallback(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x28);
    *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x28) = p0;
    OS_RestoreInterrupts(t0, OSi_SystemCallbackInSwitchThread);
    return t1;
}

#pragma thumb reset
