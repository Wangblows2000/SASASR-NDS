#include <nitro/types.h>
#include "libs/NitroWiFi/ssl/rca4.h"

#pragma thumb on
void CPSi_rc4_init(CPSRc4Ctx *c, const u8 *key, s32 keylen) {
    s32 n;
    u8 t;
    u8 *s;
    u8 j;
    u8 k;
    c->i = 0;
    c->j = 0;
    s = c->s;
    for (n = 0; n < 0x100; n++)
        s[n] = n;
    k = 0;
    j = 0;
    for (n = 0; n < 0x100; n++) {
        t = s[n];
        j += (u8)(t + key[k]);
        s[n] = s[j];
        s[j] = t;
        k++;
        if (k >= keylen)
            k = 0;
    }
}

void CPSi_rc4_crypt(CPSRc4Ctx *c, u8 *data, s32 len) {
    s32 n;
    u8 i;
    u8 j;
    u8 *s;
    u8 a;
    u8 b;
    i = c->i;
    j = c->j;
    s = c->s;
    for (n = 0; n < len; n++) {
        i++;
        a = s[i];
        j += a;
        b = s[j];
        s[i] = b;
        s[j] = a;
        data[n] ^= s[(u8)(a + b)];
    }
    c->i = i;
    c->j = j;
}
#pragma thumb reset

