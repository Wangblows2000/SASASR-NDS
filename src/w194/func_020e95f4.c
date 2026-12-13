#include <nitro/types.h>

void func_020e95b8(u8 *s);
void func_020e95b4(u8 *s);

#pragma thumb on
int func_020e95f4(void *unused, u8 *buf, u32 *len) {
    u8 last;
    if (*len > 1) {
        u8 *p = buf + *len - 1;
        last = *p;
        *p = 0;
        func_020e95b8(buf);
        func_020e95b4(&last);
    } else {
        func_020e95b4(buf);
    }
    return 0;
}
#pragma thumb reset
