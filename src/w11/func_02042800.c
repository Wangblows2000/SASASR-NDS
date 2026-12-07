#include <nitro/types.h>

#pragma thumb on

extern u32 data_027e018c;
s32 func_02042fb8(u32 a);

s32 func_02042800(void)
{
    switch (func_02042fb8(data_027e018c)) {
    case 2:
        return 2;
    case 1:
        return 2;
    case 3:
    default:
        return 100;
    }
}

#pragma thumb reset
