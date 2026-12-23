#include <nitro/types.h>

#pragma thumb on

void *memcpy(void *dst, const void *src, u32 n);

void ghiEncryptorWriteNBOLength(void *dst, u32 v, u32 n) {
    u32 be = (u8)(v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
    u8 *p = (u8 *)&be;
    if (n <= 4) {
        memcpy(dst, p + (4 - n), n);
    }
}

#pragma thumb reset
