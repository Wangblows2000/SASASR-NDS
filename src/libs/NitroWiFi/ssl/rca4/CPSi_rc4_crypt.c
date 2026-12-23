#include <nitro/types.h>

typedef struct {
    u8 i;
    u8 j;
    u8 s[0x100];
} UnkRc4_020bf834;

#pragma thumb on
void CPSi_rc4_crypt(UnkRc4_020bf834 *c, u8 *data, s32 len) {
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
