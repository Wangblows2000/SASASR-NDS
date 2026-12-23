#include <nitro/types.h>

void sys_write0(u8 *s);
void sys_writec(u8 *s);

#pragma thumb on
int __write_console(void *unused, u8 *buf, u32 *len) {
    u8 last;
    if (*len > 1) {
        u8 *p = buf + *len - 1;
        last = *p;
        *p = 0;
        sys_write0(buf);
        sys_writec(&last);
    } else {
        sys_writec(buf);
    }
    return 0;
}
#pragma thumb reset
