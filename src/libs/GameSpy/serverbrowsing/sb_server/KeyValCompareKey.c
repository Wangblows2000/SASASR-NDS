#include <nitro/types.h>

#pragma thumb on

s32 stricmp(const char *a, const char *b);

s32 KeyValCompareKey(const char **a, const char **b) {
    if (*a == 0 || *b == 0) {
        return 1;
    }
    return stricmp(*a, *b);
}

#pragma thumb reset
