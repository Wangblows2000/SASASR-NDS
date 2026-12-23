// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct W25Rc4 W25Rc4;

u32 AOSS_Rc4NextByte(W25Rc4 *c);

void AOSS_Rc4Crypt(W25Rc4 *c, u8 *out, const u8 *in, u32 len) {
    u32 i;
    u8 x;
    for (i = 0; i < len; i++) {
        x = AOSS_Rc4NextByte(c);
        out[i] = in[i] ^ x;
    }
}

#pragma thumb reset
