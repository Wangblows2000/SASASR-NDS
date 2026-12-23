#include <nitro/types.h>

#pragma thumb on

extern s8 sAlternateEncoding_nonport[];
extern s8 sUrlSafeEncoding_nonport[];
extern s8 sDefaultEncoding_nonport[];
void QuartToTrip(const u8 *src, u8 *dst, s32 n);
void memset(void *dst, s32 c, u32 n);

void B64Decode(const s8 *src, u8 *dst, s32 len, s32 *outLen, s32 mode) {
    const s8 *tab;
    s32 i = 0;
    s32 n = 0;
    u8 buf[4];
    s32 c;
    switch (mode) {
    case 1:
        tab = sAlternateEncoding_nonport;
        break;
    case 2:
        tab = sUrlSafeEncoding_nonport;
        break;
    default:
        tab = sDefaultEncoding_nonport;
        break;
    }
    if (len <= 0) {
        if (outLen != NULL) {
            *outLen = 0;
        }
        *dst = 0;
        return;
    }
    for (; i < len && src[i] != tab[2]; i++) {
        c = src[i];
        if (c >= '0' && c <= '9') {
            buf[i % 4] = c + 4;
        } else if (c >= 'a' && c <= 'z') {
            buf[i % 4] = c - 0x47;
        } else if (c >= 'A' && c <= 'Z') {
            buf[i % 4] = c - 0x41;
        } else if (tab[0] == c) {
            buf[i % 4] = 0x3e;
        } else if (tab[1] == c) {
            buf[i % 4] = 0x3f;
        } else if (tab[2] == src[i] || src[i] == 0) {
            break;
        } else {
            if (outLen != NULL) {
                *outLen = 0;
            }
            *dst = 0;
            return;
        }
        if (i % 4 == 3) {
            QuartToTrip(buf, dst + n, 4);
            n += 3;
        }
    }
    if (i != 0 && (i %= 4) != 0) {
        memset(buf + i, tab[2], 4 - i);
        QuartToTrip(buf, dst + n, i);
        if (i == 3) {
            n += 2;
        } else {
            n += 1;
        }
    }
    if (outLen != NULL) {
        *outLen = n;
    }
}

#pragma thumb reset
