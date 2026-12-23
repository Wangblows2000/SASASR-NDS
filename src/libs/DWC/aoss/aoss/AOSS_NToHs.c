#include <nitro/types.h>

#pragma thumb on
u16 AOSS_NToHs(s32 x) {
    return (u16)((u8)(x >> 8) | ((x << 8) & 0xff00));
}
#pragma thumb reset
