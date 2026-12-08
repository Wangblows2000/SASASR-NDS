#include <nitro/types.h>

#pragma thumb on

BOOL func_02091a04(u8 aid);
u8 func_02091814(void);
BOOL func_0209a1fc(u8 aid, const void *buf, s32 size);
BOOL func_0209a924(u32 mask, const void *buf, s32 size);

u32 func_0209a268(u32 mask, const void *buf, s32 size) {
    u8 i;
    u32 conn;
    u32 bit;
    u32 single;
    u32 multi;

    conn = 0;
    for (i = 0; i < 32; i++) {
        if (func_02091a04(i)) {
            conn |= 1 << i;
        }
    }
    single = mask & conn & ~(1 << func_02091814());
    multi = mask & ~conn & ~(1 << func_02091814());
    for (i = 0; i < 32; i++) {
        bit = (i != 0) ? (1 << i) : 1;
        if (single & bit) {
            if (!func_0209a1fc(i, buf, size)) {
                mask &= ~bit;
            }
        }
    }
    if (multi) {
        if (!func_0209a924(multi, buf, size)) {
            mask &= ~multi;
        }
    }
    return mask;
}

#pragma thumb reset
