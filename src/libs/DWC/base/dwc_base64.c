#include <nitro/types.h>
#include "libs/DWC/base/dwc_base64.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

s32 DWC_Base64Encode(const u8 *src, u32 len, char *dst, u32 cap) {
    u8 buf[3];
    const u8 *end;
    u32 need;
    u32 pad;
    char *p;
    u32 bits;
    u32 chars;

    need = len / 3 * 4 + ((len % 3 != 0) ? 4 : 0);
    if (dst == NULL) {
        return need;
    }
    if (cap < need) {
        return -1;
    }
    end = src + len;
    p = dst;
    while (src != end) {
        u32 n = end - src;
        bits = n * 8;
        chars = bits / 6 + ((bits % 6 != 0) ? 1 : 0);
        if ((s32)n >= 3) {
            n = 3;
        }
        MI_CpuFill8(buf, 0, 3);
        MI_CpuCopy8(src, buf, n);
        p[0] = sBase64Digits_dwc_base64[buf[0] >> 2];
        p[1] = chars >= 2 ? sBase64Digits_dwc_base64[((buf[0] << 4) & 0x3f) | (buf[1] >> 4)] : '*';
        p[2] = chars >= 3 ? sBase64Digits_dwc_base64[((buf[1] << 2) & 0x3f) | (buf[2] >> 6)] : '*';
        p[3] = chars >= 4 ? sBase64Digits_dwc_base64[buf[2] & 0x3f] : '*';
        p += 4;
        src += n;
    }
    return p - dst;
}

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

