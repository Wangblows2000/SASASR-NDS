#include <nitro/types.h>
extern u32 data_021263a4[];
#pragma thumb on
void func_020c6644(u32 m) {
    data_021263a4[0] &= ~m;
}
#pragma thumb reset
