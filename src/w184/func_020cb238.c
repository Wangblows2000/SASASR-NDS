#include <nitro/types.h>
s32 func_020cb1d4(const u8 *s, s32 pos);
#pragma thumb on
s32 func_020cb238(const u8 *s, s32 pos) {
    do { pos = func_020cb1d4(s, pos); } while (pos >= 0 && s[pos] != 0x2f && s[pos] != 0x5c); return pos;
}
#pragma thumb reset
