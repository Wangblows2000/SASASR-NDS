#include <nitro/types.h>

#pragma thumb on
BOOL func_020752e4(const u8 *o) {
    return (*(u32 *)(o + 0x20) & 1) == 1;
}
#pragma thumb reset
