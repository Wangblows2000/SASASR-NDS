// asm: hand-written thumb jump veneer via r1 (CW tail calls always use r3: 232 of 232 others in the ROM)
#include <nitro/types.h>

void OS_UnlockCartridge(s32 lockId);

#pragma thumb on

asm void OS_UnLockCartridge_veneer(s32 lockId) {
    ldr r1, =OS_UnlockCartridge
    bx r1
}

#pragma thumb reset
