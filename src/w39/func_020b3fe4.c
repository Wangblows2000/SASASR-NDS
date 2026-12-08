#include <nitro/types.h>

#pragma thumb on

int func_020b3860(s8 *s, int n);

BOOL func_020b3fe4(s8 *s, int n) {
    int r;
    while (n > 0 && s[0] != 0) {
        r = func_020b3860(s, n);
        if (r < 0) {
            return FALSE;
        }
        n -= r;
        s += r;
        r = func_020b3860(s, n);
        if (r < 0) {
            return FALSE;
        }
        s += r;
        n -= r;
    }
    if (n == 0) {
        return FALSE;
    }
    return s[0] == 0;
}

#pragma thumb reset
