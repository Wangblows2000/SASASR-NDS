#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on


u32 func_020bb3c4(void) {
    data_02121dd8.seed = data_02121e58.mul * data_02121dd8.seed + data_02121e58.add;
    return (u32)(data_02121dd8.seed >> 32);
}

#pragma thumb reset
