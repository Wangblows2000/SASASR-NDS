#include <nitro/types.h>

#pragma thumb on

s32 func_020e6b14(const char *a, const char *b);

s32 func_020b2dc0(const char **a, const char **b) {
    if (*a == 0 || *b == 0) {
        return 1;
    }
    return func_020e6b14(*a, *b);
}

#pragma thumb reset
