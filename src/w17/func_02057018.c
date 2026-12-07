#include <nitro/types.h>

extern u8 data_02102ddc[];
s32 func_020e378c(const char *s);

static inline s32 lower_02057018(s32 c) {
    if (c >= 0 && c < 0x80) {
        c = data_02102ddc[c];
    }
    return c;
}

#pragma thumb on
s32 func_02057018(const char *a, const char *b) {
    s32 len = func_020e378c(a);
    s32 i;
    if (len != func_020e378c(b)) {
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
