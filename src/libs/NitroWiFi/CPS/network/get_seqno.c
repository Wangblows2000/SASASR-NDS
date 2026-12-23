#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on


u32 get_seqno(void) {
    wfailed.seed = data_02121e58.mul * wfailed.seed + data_02121e58.add;
    return (u32)(wfailed.seed >> 32);
}

#pragma thumb reset
