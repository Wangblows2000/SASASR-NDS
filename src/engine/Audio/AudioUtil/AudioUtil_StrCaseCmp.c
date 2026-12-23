#include <nitro/types.h>

extern u8 __upper_mapC[];
s32 strlen(const char *s);

static inline s32 lower_02057018(s32 c) {
    if (c >= 0 && c < 0x80) {
        c = __upper_mapC[c];
    }
    return c;
}

#pragma thumb on
s32 AudioUtil_StrCaseCmp(const char *a, const char *b) {
    s32 len = strlen(a);
    s32 i;
    if (len != strlen(b)) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        s32 cb = lower_02057018(b[i]);
        s32 ca = lower_02057018(a[i]);
        if (ca != cb) {
            return -1;
        }
    }
    return 0;
}
#pragma thumb reset
