#include <nitro/types.h>

#pragma thumb on

BOOL G3X_GetMtxStackLevelPV(u32 *p);
BOOL G3X_GetMtxStackLevelPJ(u32 *p);

void G3X_InitMtxStack(void) {
    u32 a;
    u32 b;
    *(vu32 *)0x04000600 |= 0x8000;
    while (G3X_GetMtxStackLevelPV(&a)) {
    }
    while (G3X_GetMtxStackLevelPJ(&b)) {
    }
    *(vu32 *)0x04000440 = 3;
    *(vu32 *)0x04000454 = 0;
    *(vu32 *)0x04000440 = 0;
    if (b) {
        *(vu32 *)0x04000448 = b;
    }
    *(vu32 *)0x04000454 = 0;
    *(vu32 *)0x04000440 = 2;
    *(vu32 *)0x04000448 = a;
    *(vu32 *)0x04000454 = 0;
}

#pragma thumb reset
