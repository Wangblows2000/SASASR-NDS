#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} UnkBits_020707f4;

BOOL func_0206fac0(s32 mode);
s8 func_02070914(void);
u32 func_020706a4(u8 *o, u32 st);
u32 func_020703b8(u8 *o);

u32 func_020707f4(u8 *o) {
    if (*(u16 *)(o + 0xd16) != 0 && func_0206fac0(2) == 1) {
        o[0xd11] = func_02070914();
        if ((s8)o[0xd11] < 0) {
            o[0xd15] = 0;
            return func_020706a4(o, 5);
        }
        return 5;
    }
    if (((UnkBits_020707f4 *)(o + 0xd0b))->hi < 1) {
        return func_020703b8(o);
    }
    return 6;
}

#pragma thumb reset
