#include <nitro/types.h>
#include "libs/NitroSDK/math/checksum.h"

#pragma thumb on

u8 MATH_CalcChecksum8(const u8 *p, u32 len) {
    u32 sum = 0;
    u32 n;
    if ((u32)p & 1) {
        sum += *p++;
        len--;
    }
    while (len >> 17) {
        len -= 0x20000;
        n = 0x10000;
        do {
            sum += *(const u16 *)p;
            p += 2;
        } while (--n);
        sum = (sum >> 16) + (sum & 0xffff);
        sum = (u16)(sum + (sum >> 16));
    }
    for (n = len >> 1; n != 0; n--) {
        sum += *(const u16 *)p;
        p += 2;
    }
    if (len & 1) {
        sum += *p;
    }
    sum = (sum >> 16) + (sum & 0xffff);
    sum = (u16)(sum + (sum >> 16));
    sum = (sum >> 8) + (sum & 0xff);
    sum = sum + (sum >> 8);
    return (u8)~sum;
}

#pragma thumb reset
