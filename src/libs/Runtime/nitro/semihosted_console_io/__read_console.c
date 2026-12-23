#include <nitro/types.h>

u8 sys_readc(void);

#pragma thumb on
int __read_console(void *unused, u8 *buf, u32 *len) {
    u32 n = *len;
    u32 i;
    u8 c;
    for (i = 0; i < n; i++) {
        buf[i] = sys_readc();
        c = *(volatile u8 *)&buf[i];
        if (c == '\r' || c == '\n') {
            *len = i + 1;
            break;
        }
    }
    return 0;
}
#pragma thumb reset
