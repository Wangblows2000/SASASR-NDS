#include <nitro/types.h>
extern u32 data_021263a4[];
void func_020d9154(u32 m, s32 x);
#pragma thumb on
void func_020c6628(u32 m) {
    if (m) {
        func_020d9154(m, 0);
        data_021263a4[2] &= ~m;
    }
}
#pragma thumb reset
