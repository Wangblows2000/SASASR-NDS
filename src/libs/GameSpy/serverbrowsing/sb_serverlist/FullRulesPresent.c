#include <nitro/types.h>

#pragma thumb on

int NTSLengthSB(s8 *s, int n);

BOOL FullRulesPresent(s8 *s, int n) {
    int r;
    while (n > 0 && s[0] != 0) {
        r = NTSLengthSB(s, n);
        if (r < 0) {
            return FALSE;
        }
        n -= r;
        s += r;
        r = NTSLengthSB(s, n);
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
