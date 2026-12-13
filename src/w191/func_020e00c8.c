#include <nitro/types.h>

s32 func_020d88dc(u32 tag, u32 data, u32 flag);
void WaitByLoop(s32 n);

#pragma thumb on
void func_020e00c8(u32 data) {
    while (func_020d88dc(0xd, data, 0) != 0) {
        WaitByLoop(1);
    }
}
#pragma thumb reset
