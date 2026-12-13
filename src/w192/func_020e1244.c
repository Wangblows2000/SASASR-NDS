#include <nitro/types.h>

s32 func_020e1234(char *buf, u16 wc);
void func_020e3818(char *dst, const char *src, u32 n);

#pragma thumb on
u32 func_020e1244(char *s, const u16 *pwcs, u32 n) {
    char buf[4];
    u32 count = 0;
    u32 len;

    if (s == NULL || pwcs == NULL) {
        return 0;
    }
    while (count <= n) {
        if (*pwcs == 0) {
            s[count] = 0;
            break;
        }
        len = func_020e1234(buf, *pwcs++);
        if (count + len > n) {
            break;
        }
        func_020e3818(s + count, buf, len);
        count += len;
    }
    return count;
}
#pragma thumb reset
