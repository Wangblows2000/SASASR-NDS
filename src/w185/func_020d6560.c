#include <nitro/types.h>
s32 func_020d88dc(u32 tag, u32 data, BOOL flag);
#pragma thumb on
void func_020d6560(u32 x) {
    while (func_020d88dc(0xc, x << 8, FALSE) != 0)
        ;
}
#pragma thumb reset
