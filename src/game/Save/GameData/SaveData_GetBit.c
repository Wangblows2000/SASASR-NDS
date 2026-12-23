#include <nitro/types.h>

#pragma thumb on

u8 SaveData_GetBit(void *o, s32 i, u8 *bits)
{
    return (u8)((bits[(u32)i >> 3] >> (i & 7)) & 1);
}

#pragma thumb reset
