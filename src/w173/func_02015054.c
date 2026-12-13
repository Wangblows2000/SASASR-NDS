#include <nitro/types.h>

#pragma thumb on

u8 func_02015054(void *o, s32 i, u8 *bits)
{
    return (u8)((bits[(u32)i >> 3] >> (i & 7)) & 1);
}

#pragma thumb reset
