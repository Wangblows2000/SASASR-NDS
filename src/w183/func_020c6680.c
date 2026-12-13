#include <nitro/types.h>
extern u32 data_021263a4[];
#pragma thumb on
void func_020c6680(s32 n) {
    data_021263a4[1] &= ~(1 << n);
}
#pragma thumb reset
