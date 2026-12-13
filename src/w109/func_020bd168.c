#include <nitro/types.h>

#pragma thumb on

s32 func_020bd150(const char *s);

BOOL func_020bd168(const char *s, const char *pat) {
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
        ls = func_020bd150(s);
        lp = func_020bd150(pat);
        if (lp > ls) return TRUE;
        s += ls - lp;
    } while (1);
}

#pragma thumb reset
