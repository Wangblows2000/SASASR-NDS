#include <nitro/types.h>

#pragma thumb on

u32 calc_checksum_do(const u32 *p, u32 len, u32 init) {
    u32 odd = (u32)p & 3;
    u32 sum = 0;
    u32 w;

    if (odd != 0) {
        p = (const u32 *)((u32)p & ~3);
        w = *p;
        p++;
        switch (odd) {
        case 1:
            w &= ~0xff;
            if (len < 3) {
                len += 1;
                goto tail;
            }
            len -= 3;
            break;
        case 2:
            w &= 0xffff0000;
            if (len < 2) {
                len += 2;
                goto tail;
            }
            len -= 2;
            break;
        default:
            w &= 0xff000000;
            len -= 1;
            break;
        }
        sum = w;
    }
    while (len >= 4) {
        w = *p;
        sum += w;
        if (sum < w) {
            sum++;
        }
        len -= 4;
        p++;
    }
    if (len != 0) {
        w = *p;
    tail:
        if (len == 1) {
            w = (u8)w;
        } else if (len == 2) {
            w = (u16)w;
        } else {
            w &= 0xffffff;
        }
        sum += w;
        if (sum < w) {
            sum++;
        }
    }
    sum = (sum & 0xffff) + (sum >> 16);
    sum = (sum & 0xffff) + (sum >> 16);
    if (!(odd & 1)) {
        sum = (sum >> 8) + ((sum << 8) & 0xff00);
    }
    sum += init;
    return (sum & 0xffff) + (sum >> 16);
}

#pragma thumb reset
