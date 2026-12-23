/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_UseAlarm[];
s32 OSi_SetTimerReserved();
s32 OS_DisableIrqMask();

void OS_InitAlarm(void) {
    if (*(u16 *)OSi_UseAlarm == 0) {
        *(u16 *)OSi_UseAlarm = 1;
        OSi_SetTimerReserved(1);
        *(u32 *)((u8 *)OSi_UseAlarm + 0x4) = 0;
        *(u32 *)((u8 *)OSi_UseAlarm + 0x8) = 0;
        OS_DisableIrqMask(0x10);
    }
}

#pragma thumb reset
