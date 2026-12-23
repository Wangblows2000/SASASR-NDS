/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_UseTick[];
s32 OSi_SetTimerReserved();
void OSi_CountUpTick();
s32 OS_SetIrqFunction();
s32 OS_EnableIrqMask();

void OS_InitTick(void) {
    if (*(u16 *)OSi_UseTick == 0) {
        *(u16 *)OSi_UseTick = 1;
        OSi_SetTimerReserved(0);
        *(u32 *)((u8 *)OSi_UseTick + 0x8) = 0;
        *(u32 *)((u8 *)OSi_UseTick + 0xc) = 0;
        *(volatile u16 *)0x4000102 = 0;
        *(volatile u16 *)0x4000100 = 0;
        *(volatile u16 *)0x4000102 = 0xc1;
        OS_SetIrqFunction(8, (u32)OSi_CountUpTick);
        OS_EnableIrqMask(8);
        *(u32 *)((u8 *)OSi_UseTick + 0x4) = 0;
    }
}

#pragma thumb reset
