#include <nitro/types.h>

s32 wctomb(char *buf, u16 wc);
void strncpy(char *dst, const char *src, u32 n);

#pragma thumb on
u32 wcstombs(char *s, const u16 *pwcs, u32 n) {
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
        len = wctomb(buf, *pwcs++);
        if (count + len > n) {
            break;
        }
        strncpy(s + count, buf, len);
        count += len;
    }
    return count;
}
#pragma thumb reset
