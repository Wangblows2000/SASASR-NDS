#include <nitro/types.h>

#pragma thumb on

s32 chars_till_end(const char *s);

BOOL compare_fqdn(const char *s, const char *pat) {
    char pc;
    char sc;
    s32 ls;
    s32 lp;
    do {
        while (pc = *pat++, sc = *s++, sc == pc) {
            if (sc == 0) return FALSE;
        }
        if (pc != '*') return TRUE;
        s--;
        ls = chars_till_end(s);
        lp = chars_till_end(pat);
        if (lp > ls) return TRUE;
        s += ls - lp;
    } while (1);
}

#pragma thumb reset
