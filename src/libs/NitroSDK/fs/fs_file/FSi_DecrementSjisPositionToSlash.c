#include <nitro/types.h>
s32 FSi_DecrementSjisPosition(const u8 *s, s32 pos);
#pragma thumb on
s32 FSi_DecrementSjisPositionToSlash(const u8 *s, s32 pos) {
    do { pos = FSi_DecrementSjisPosition(s, pos); } while (pos >= 0 && s[pos] != 0x2f && s[pos] != 0x5c); return pos;
}
#pragma thumb reset
