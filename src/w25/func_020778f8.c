// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct W25Rc4 W25Rc4;

u32 func_02077924(W25Rc4 *c);

void func_020778f8(W25Rc4 *c, u8 *out, const u8 *in, u32 len) {
    u32 i;
    u8 x;
    for (i = 0; i < len; i++) {
        x = func_02077924(c);
        out[i] = in[i] ^ x;
    }
}

#pragma thumb reset
