#include <nitro/types.h>

typedef struct {
    s32 (*conv)(void *a, const void *b, u32 n);
} UnkConv_020e11ec;

typedef struct {
    u32 _0;
    u32 _4;
    UnkConv_020e11ec *conv;
} UnkLocale_020e11ec;

extern UnkLocale_020e11ec data_02113e60;

#pragma thumb on
s32 func_020e11ec(void *a, const void *b, u32 n) {
    return data_02113e60.conv->conv(a, b, n);
}
#pragma thumb reset
