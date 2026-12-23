// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

u8 AOSS_Rc4NextByte(AossRc4 *c) {
    u32 n = c->size;
    u8 *s = c->state;
    u8 i = (c->i + 1) % n;
    u8 t = s[i];
    u8 j = (t + c->j) % n;
    u8 u = s[j];
    c->i = i;
    c->j = j;
    s[j] = t;
    s[i] = u;
    return s[(t + u) % c->size];
}

#pragma thumb reset
