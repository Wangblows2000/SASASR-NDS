#include <nitro/types.h>

#pragma thumb on

BOOL func_020d88dc(u32 tag, u32 data, u32 err);
void WaitByLoop(s32 n);

void func_020ca58c(u32 data, s32 wait) {
    while (func_020d88dc(0xe, data, 0) != 0) {
        WaitByLoop(wait);
    }
}

#pragma thumb reset
