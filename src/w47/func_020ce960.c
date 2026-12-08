#include <nitro/types.h>

#pragma thumb on

BOOL func_020ceb0c(u32 *p);
BOOL func_020ceb30(u32 *p);

void func_020ce960(void) {
    u32 a;
    u32 b;
    *(vu32 *)0x04000600 |= 0x8000;
    while (func_020ceb0c(&a)) {
    }
    while (func_020ceb30(&b)) {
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
