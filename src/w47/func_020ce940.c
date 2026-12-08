#include <nitro/types.h>

#pragma thumb on

void func_020ceb68(volatile void *p);

void func_020ce940(void) {
    func_020ceb68((volatile void *)0x04000400);
    while (*(vu32 *)0x04000600 & 0x08000000) {
    }
}

#pragma thumb reset
