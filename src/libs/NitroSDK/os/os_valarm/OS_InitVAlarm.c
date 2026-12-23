/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_UseVAlarm[];
s32 OS_DisableIrqMask();

void OS_InitVAlarm(void) {
    if (*(u16 *)OSi_UseVAlarm == 0) {
        *(u16 *)OSi_UseVAlarm = 1;
        *(u32 *)((u8 *)OSi_UseVAlarm + 0xc) = 0;
        *(u32 *)((u8 *)OSi_UseVAlarm + 0x10) = 0;
        OS_DisableIrqMask(4);
        *(u32 *)((u8 *)OSi_UseVAlarm + 0x8) = 0;
        *(u32 *)((u8 *)OSi_UseVAlarm + 0x4) = 0;
    }
}

#pragma thumb reset
