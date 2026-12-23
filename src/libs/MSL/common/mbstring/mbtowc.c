#include <nitro/types.h>

typedef struct {
    s32 (*conv)(void *a, const void *b, u32 n);
} UnkConv_020e11ec;

typedef struct {
    u32 _0;
    u32 _4;
    UnkConv_020e11ec *conv;
} UnkLocale_020e11ec;

extern UnkLocale_020e11ec _current_locale;

#pragma thumb on
s32 mbtowc(void *a, const void *b, u32 n) {
    return _current_locale.conv->conv(a, b, n);
}
#pragma thumb reset
