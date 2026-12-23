#include <nitro/types.h>

#pragma thumb on

extern void OS_EnableIrqMask(u32 mask);
extern void OS_SetIrqFunction(u32 mask, void (*fn)(void));
extern void Display_OnVBlankDualScreen(void);
extern u8 gDisplayState;

void Display_EnableDualScreen(void) {
    u16 old;
    OS_EnableIrqMask(1);
    old = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | 0x1100;
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | 0x1100;
    gDisplayState = 1;
    OS_SetIrqFunction(1, Display_OnVBlankDualScreen);
}

#pragma thumb reset
