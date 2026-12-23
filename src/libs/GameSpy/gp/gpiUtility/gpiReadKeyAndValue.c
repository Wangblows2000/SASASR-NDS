#include <nitro/types.h>

#pragma thumb on

extern char data_02111590[];

void gpiSetError(u8 **p, s32 code, const char *msg);
void gpiCallErrorCallback(u8 **p, u32 a, s32 type);

int gpiReadKeyAndValue(u8 **p, const char *s, s32 *pos, char *key, char *val) {
    const char *start;
    char c;
    s32 m;
    s32 n;
    start = s + *pos;
    if (*start != '\\') {
        gpiSetError(p, 1, data_02111590);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    s = start + 2;
    c = start[1];
    n = 0;
    while (c != '\\') {
        if (c == 0) {
            gpiSetError(p, 1, data_02111590);
            gpiCallErrorCallback(p, 3, 1);
            return 3;
        }
        if (n == 0x1ff) {
            gpiSetError(p, 1, data_02111590);
            gpiCallErrorCallback(p, 3, 1);
            return 3;
        }
        *key = c;
        c = *s;
        key++;
        n++;
        s++;
    }
    *key = 0;
    m = 0;
    while ((c = *s++) != '\\' && c != 0) {
        if (m == 0x1ff) {
            gpiSetError(p, 1, data_02111590);
            gpiCallErrorCallback(p, 3, 1);
            return 3;
        }
        *val = c;
        val++;
        m++;
    }
    *val = 0;
    *pos += s - start - 1;
    return 0;
}

#pragma thumb reset
