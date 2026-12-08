#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>
#include <w23/slots_0206fb.h>

#pragma thumb on

extern u8 data_020fab2c[];
s32 func_020e392c(const void *a, const void *b, u32 n);

s32 func_0206fb4c(u8 *x) {
    u8 *o = (u8 *)func_0206f1cc(0x10);
    u8 k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 6) {
        s32 n = 8;
        if (func_020e392c(x + 0xc, data_020fab2c, n) == 0) {
            return n;
        }
    }
    return 0;
}

#pragma thumb reset
