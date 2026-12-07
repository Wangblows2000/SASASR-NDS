#include <nitro/types.h>

#pragma thumb on

extern char data_021081c4[];
s32 func_02092508(const char *a, const char *b, s32 n);

s32 func_02044928(const char *s)
{
    s32 r = func_02092508(s, data_021081c4, -1);
    if (r < 0) {
        return 0;
    }
    if (r != 0) {
        return 0;
    }
    return 10;
}

#pragma thumb reset
