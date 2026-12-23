// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

void AOSS_Rc4Init(AossRc4 *c, const u8 *key, u32 keylen, u32 n) {
    u8 *s = c->state;
    u32 a;
    u32 i;
    u32 j;
    u32 k;
    u8 t;
    u8 u;
    c->j = 0;
    c->i = 0;
    c->size = n;
    for (a = 0; a < n; a++) {
        s[a] = a;
    }
    j = 0;
    k = 0;
    i = 0;
    for (; i < n; i++) {
        t = s[i];
        j = (j + key[k] + t) % c->size;
        u = s[j];
        s[j] = t;
        s[i] = u;
        if (++k >= keylen) {
            k = 0;
        }
    }
}

#pragma thumb reset
