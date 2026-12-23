#include <nitro/types.h>

#pragma thumb on

u16 MBi_calc_cksum(const u16 *p, s32 len) {
    u32 sum = 0;
    s32 n;
    for (n = len >> 1; n > 0; n--) {
        sum += *p++;
    }
    sum = (sum >> 16) + (sum & 0xffff);
    sum += sum >> 16;
    return (u16)(sum ^ 0xffff);
}

#pragma thumb reset
