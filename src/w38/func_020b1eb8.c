#include <nitro/types.h>

#pragma thumb on

extern char *data_02113140[];
extern char *data_021131c0;
s32 func_020e3870(const char *a, const char *b);

BOOL func_020b1eb8(const char *s) {
    if (func_020e3870(s, data_02113140[31]) == 0 || func_020e3870(s, data_021131c0) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
