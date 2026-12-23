#include <nitro/types.h>

#pragma thumb on

extern s32 strlen(const char *s);
extern s32 memcmp(const char *a, const char *b, s32 n);

BOOL DWCUtilFile_HasSuffix(const char *a, const char *b, s32 n) {
    s32 la = strlen(a);
    s32 lb = strlen(b);
    if (la < n || lb < n) {
        return FALSE;
    }
    if (memcmp(a + (la - n), b + (lb - n), n) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
