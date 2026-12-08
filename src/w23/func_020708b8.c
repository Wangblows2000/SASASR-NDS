#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

u32 func_020b5468(void);

static inline BOOL bitSet(u16 bit) {
    if (func_020b5468() & bit) {
        return TRUE;
    } else {
        return FALSE;
    }
}

s8 func_020708b8(s8 i) {
    u8 *o = (u8 *)func_0206f1cc(0x10);
    u16 bit;
    i += 2;
    bit = 1 << i;
    for (; i <= *(u16 *)(o + 0xd1e); i += 2) {
        if (bitSet(bit) == TRUE) {
            break;
        }
        bit <<= 2;
    }
    if (i > *(u16 *)(o + 0xd1e)) {
        i = -1;
    }
    return i;
}

#pragma thumb reset
