#include <nitro/types.h>

extern s16 data_020fe5b8[];

#pragma thumb on
void func_02011648(s32 *out, const s32 *ang)
{
    u16 idx = (u16)(((s64)*ang * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    *out = data_020fe5b8[(idx >> 4) * 2 + 1];
}
#pragma thumb reset
