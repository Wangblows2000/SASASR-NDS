#include <nitro/types.h>

#pragma thumb on
u16 func_02077ca0(s32 x) {
    return (u16)((u8)(x >> 8) | ((x << 8) & 0xff00));
}
#pragma thumb reset
