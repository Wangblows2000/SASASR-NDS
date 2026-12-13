#include <nitro/types.h>

s32 func_020d88dc(u32 cmd, u32 data, u32 x);

#pragma thumb on
void func_020d9700(void) {
    while (func_020d88dc(7, 0, 0) < 0) {
    }
}
#pragma thumb reset
