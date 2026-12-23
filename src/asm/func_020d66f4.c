// asm: hand-written thumb jump veneer via r1 (CW tail calls always use r3: 232 of 232 others in the ROM)
#include <nitro/types.h>

void func_020d66dc(s32 lockId);

#pragma thumb on

asm void func_020d66f4(s32 lockId) {
    ldr r1, =func_020d66dc
    bx r1
}

#pragma thumb reset
