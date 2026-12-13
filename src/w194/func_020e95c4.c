#include <nitro/types.h>

u8 func_020e95bc(void);

#pragma thumb on
int func_020e95c4(void *unused, u8 *buf, u32 *len) {
    u32 n = *len;
    u32 i;
    u8 c;
    for (i = 0; i < n; i++) {
        buf[i] = func_020e95bc();
        c = *(volatile u8 *)&buf[i];
        if (c == '\r' || c == '\n') {
            *len = i + 1;
            break;
        }
    }
    return 0;
}
#pragma thumb reset
