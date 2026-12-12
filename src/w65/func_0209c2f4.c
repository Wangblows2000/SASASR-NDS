#include <nitro/types.h>

#pragma thumb on

extern s8 data_020fdf49[];
extern s8 data_020fdf4f[];
extern s8 data_020fdf4c[];
void func_0209c25c(const u8 *src, u8 *dst, s32 n);
void func_020e12e0(void *dst, s32 c, u32 n);

void func_0209c2f4(const s8 *src, u8 *dst, s32 len, s32 *outLen, s32 mode) {
    const s8 *tab;
    s32 i = 0;
    s32 n = 0;
    u8 buf[4];
    s32 c;
    switch (mode) {
    case 1:
        tab = data_020fdf49;
        break;
    case 2:
        tab = data_020fdf4f;
        break;
    default:
        tab = data_020fdf4c;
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
            func_0209c25c(buf, dst + n, 4);
            n += 3;
        }
    }
    if (i != 0 && (i %= 4) != 0) {
        func_020e12e0(buf + i, tab[2], 4 - i);
        func_0209c25c(buf, dst + n, i);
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
