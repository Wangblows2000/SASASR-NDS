// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/rc4.h>

#pragma thumb on

u8 AOSS_Rc4NextByte(W25Rc4 *c) {
    u32 n = c->n;
    u8 *s = c->s;
    u8 i = (c->i + 1) % n;
    u8 t = s[i];
    u8 j = (t + c->j) % n;
    u8 u = s[j];
    c->i = i;
    c->j = j;
    s[j] = t;
    s[i] = u;
    return s[(t + u) % c->n];
}

#pragma thumb reset
