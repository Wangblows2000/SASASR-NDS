// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

void AOSS_Rc4Crypt(AossRc4 *c, u8 *out, const u8 *in, u32 len) {
    u32 i;
    u8 x;
    for (i = 0; i < len; i++) {
        x = ((u32 (*)(AossRc4 *))AOSS_Rc4NextByte)(c);
        out[i] = in[i] ^ x;
    }
}

#pragma thumb reset
