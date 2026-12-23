#include <nitro/types.h>
#include "libs/Runtime/nitro/semihosted_console_io.h"

#pragma thumb on

void sys_writec(void) {
}

void sys_write0(void) {
}

s32 sys_readc(void) {
    return 0;
}

void sys_exit(void) {
}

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

int __write_console(void *unused, u8 *buf, u32 *len) {
    u8 last;
    if (*len > 1) {
        u8 *p = buf + *len - 1;
        last = *p;
        *p = 0;
        ((void (*)(u8 *))sys_write0)(buf);
        ((void (*)(u8 *))sys_writec)(&last);
    } else {
        ((void (*)(u8 *))sys_writec)(buf);
    }
    return 0;
}

s32 __close_console(void) {
    return 0;
}

#pragma thumb reset

