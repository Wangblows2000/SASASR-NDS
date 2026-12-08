#include <nitro/types.h>

#pragma thumb on

void func_020ce9c4(void);

void func_020ce8f4(void) {
    while (*(vu32 *)0x04000600 & 0x08000000) {
    }
    *(vu32 *)0x04000600 |= 0x8000;
    *(vu16 *)0x04000060 |= 0x2000;
    *(vu16 *)0x04000060 |= 0x1000;
    func_020ce9c4();
    *(vu32 *)0x040004a4 = 0x001f0080;
    *(vu32 *)0x040004a8 = 0;
    *(vu32 *)0x040004ac = 0;
}

#pragma thumb reset
