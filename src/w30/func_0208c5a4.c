#include <nitro/types.h>

#pragma thumb on

extern s32 func_020e378c(const char *s);
extern s32 func_020e1324(const char *a, const char *b, s32 n);

BOOL func_0208c5a4(const char *a, const char *b, s32 n) {
    s32 la = func_020e378c(a);
    s32 lb = func_020e378c(b);
    if (la < n || lb < n) {
        return FALSE;
    }
    if (func_020e1324(a + (la - n), b + (lb - n), n) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
