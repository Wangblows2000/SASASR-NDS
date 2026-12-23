#include <nitro/types.h>

#pragma thumb on

u8 GOAByteDecrypt(void *s, u8 b);

void GOADecrypt(void *s, u8 *buf, s32 len) {
    s32 i;
    for (i = 0; i < len; i++) {
        buf[i] = GOAByteDecrypt(s, buf[i]);
    }
}

#pragma thumb reset
