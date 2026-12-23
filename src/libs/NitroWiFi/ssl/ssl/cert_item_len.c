#include <nitro/types.h>

#pragma thumb on

s32 cert_item_len(u8 **pp) {
    u8 *p = *pp;
    u32 len = *p++;
    u32 n;
    if (len & 0x80) {
        n = len & 0x7f;
        len = 0;
        while (n-- != 0) {
            if (len & 0xff000000) return -1;
            len = (len << 8) + *p++;
        }
    }
    *pp = p;
    return len;
}

#pragma thumb reset
