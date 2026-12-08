#include <nitro/types.h>

#pragma thumb on

typedef struct {
    const char *s[2];
} UnkStrs_020b29e4;

extern UnkStrs_020b29e4 data_021135d0;
s32 func_020e3870(const char *a, const char *b);

BOOL func_020b29e4(const char *s) {
    UnkStrs_020b29e4 t = data_021135d0;
    u32 i;
    for (i = 0; i < 2; i++) {
        if (func_020e3870(s, t.s[i]) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
