/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 OSi_SystemCallbackInSwitchThread[];
s32 OSi_ExitThread_ArgSpecified();

void OS_ExitThread(void) {
    OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified(*(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x20), 0);
}

#pragma thumb reset
