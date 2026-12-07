#include <nitro/types.h>

#pragma thumb on

extern s16 data_020fe5b8[];

void func_02011600(fx32 *out, const fx32 *deg) {
    u16 idx = (u16)(((s64)*deg * 0x28be60db9391LL + 0x80000000000LL) >> 44);
    *out = data_020fe5b8[(idx >> 4) * 2 + 0];
}

#pragma thumb reset
