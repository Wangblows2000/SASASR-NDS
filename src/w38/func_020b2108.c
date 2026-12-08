#include <nitro/types.h>

#pragma thumb on

u8 func_020b2074(void *s, u8 b);

void func_020b2108(void *s, u8 *buf, s32 len) {
    s32 i;
    for (i = 0; i < len; i++) {
        buf[i] = func_020b2074(s, buf[i]);
    }
}

#pragma thumb reset
