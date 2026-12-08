#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} UnkBits_020703b8;

BOOL func_0206fac0(s32 mode);
s8 func_02070850(s32 a);

u32 func_020703b8(u8 *o) {
    o[0xd15] = 0;
    ((UnkBits_020703b8 *)(o + 0xd0b))->hi++;
    func_0206fac0(0);
    o[0xd11] = func_02070850(1);
    return 3;
}

#pragma thumb reset
