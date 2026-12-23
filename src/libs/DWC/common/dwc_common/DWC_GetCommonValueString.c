#include <nitro/types.h>

#pragma thumb on

char *strchr(const char *, s32);
u32 strlen(const char *);
s32 strncmp(const char *, const char *, u32);
void strncpy(char *, const char *, u32);

s32 DWC_GetCommonValueString(const char *key, char *out, const char *src, s32 ch) {
    char *p;
    char *q;
    s32 len;
    p = strchr(src, ch);
    if (p == 0) {
        return -1;
    }
    for (;;) {
        if (strncmp(p + 1, key, strlen(key)) == 0 && ((char *)strlen(key))[(u32)p + 1] == ch) {
            break;
        }
        q = strchr(p + 1, ch);
        if (q == 0) {
            return -1;
        }
        p = strchr(q + 1, ch);
        if (p == 0) {
            return -1;
        }
    }
    p = strchr(p + 1, ch);
    if (p == 0) {
        return -1;
    }
    q = strchr(p + 1, ch);
    if (q != 0) {
        len = q - (p + 1);
    } else {
        len = strlen(p + 1);
    }
    if (out == 0) {
        return len;
    }
    strncpy(out, p + 1, len);
    out[len] = 0;
    return len;
}

#pragma thumb reset
