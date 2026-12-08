#include <nitro/types.h>

typedef struct {
    u8 i;
    u8 j;
    u8 s[0x100];
} UnkRc4_020bf7e8;

#pragma thumb on
void func_020bf7e8(UnkRc4_020bf7e8 *c, const u8 *key, s32 keylen) {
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
#pragma thumb reset
