#include <nitro/types.h>

#pragma thumb on

s32 DWC_Base64Decode(const char *src, s32 len, u8 *dst, u32 cap) {
    s8 q[4];
    s32 bits;
    s32 i;
    s32 out;
    s32 n;
    u8 *p;

    if (len & 3) {
        return -1;
    }
    bits = 0;
    for (i = 0; i < len; i++) {
        if (src[i] != '*') {
            bits += 6;
        }
    }
    out = bits / 8;
    if (dst == NULL) {
        return out;
    }
    if (cap < out) {
        return -1;
    }
    if (len == 0) {
        return 0;
    }
    p = dst;
    do {
        for (i = 0; i < 4; i++) {
            char c = src[i];
            if (c >= 'A' && c <= 'Z') {
                q[i] = c - 'A';
            } else if (c >= 'a' && c <= 'z') {
                q[i] = c - 'a' + 26;
            } else if (c >= '0' && c <= '9') {
                q[i] = c - '0' + 52;
            } else if (c == '.') {
                q[i] = 62;
            } else if (c == '-') {
                q[i] = 63;
            } else {
                q[i] = 0;
            }
        }
        src += 4;
        p[0] = (q[0] << 2) | (q[1] >> 4);
        if ((n = (p + 1) - dst) >= out) {
            break;
        }
        p[1] = (q[1] << 4) | (q[2] >> 2);
        if ((n = (p + 2) - dst) >= out) {
            break;
        }
        p[2] = (q[2] << 6) | q[3];
        p += 3;
    } while ((n = p - dst) < out);
    return n;
}

#pragma thumb reset
