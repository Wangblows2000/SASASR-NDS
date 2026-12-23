#include <nitro/types.h>
#include "w34/sha1.h"

#pragma thumb on

void swap_byte(u8 *a, u8 *b);

void RC4Encrypt(W34Rc4 *st, const u8 *in, u8 *out, s32 len) {
    s32 i;
    u8 y;
    u8 x;
    for (i = 0; i < len; i++) {
        y = st->y;
        st->x++;
        x = *(volatile u8 *)&st->x;
        st->y = y + st->s[x];
        swap_byte(st->s + x, st->s + *(volatile u8 *)&st->y);
        out[i] = in[i] ^ st->s[(u8)(st->s[st->x] + st->s[st->y])];
    }
}

#pragma thumb reset
