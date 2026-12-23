#include <nitro/types.h>

#pragma thumb on

void G3X_ClearFifo(void);
void G3X_InitMtxStack(void);
void G3X_InitTable(void);

void G3X_Init(void) {
    G3X_ClearFifo();
    *(vu32 *)0x04000504 = 0;
    while (*(vu32 *)0x04000600 & 0x08000000) {
    }
    *(vu16 *)0x04000060 = 0;
    *(vu32 *)0x04000600 = 0;
    *(vu32 *)0x04000010 = 0;
    *(vu16 *)0x04000060 |= 0x2000;
    *(vu16 *)0x04000060 |= 0x1000;
    *(vu16 *)0x04000060 &= ~0x3002;
    *(vu16 *)0x04000060 = (u16)((*(vu16 *)0x04000060 & ~0x3000) | 0x10);
    *(vu16 *)0x04000060 &= 0xcffb;
    *(vu32 *)0x04000600 |= 0x8000;
    *(vu32 *)0x04000600 = (*(vu32 *)0x04000600 & 0x3fffffff) | 0x80000000;
    G3X_InitMtxStack();
    *(vu32 *)0x04000350 = 0;
    *(vu16 *)0x04000354 = 0x7fff;
    *(vu16 *)0x04000356 = 0;
    *(vu32 *)0x04000358 = 0;
    *(vu16 *)0x0400035c = 0;
    *(vu16 *)0x04000008 &= ~3;
    G3X_InitTable();
    *(vu32 *)0x040004a4 = 0x001f0080;
    *(vu32 *)0x040004a8 = 0;
    *(vu32 *)0x040004ac = 0;
}

#pragma thumb reset
