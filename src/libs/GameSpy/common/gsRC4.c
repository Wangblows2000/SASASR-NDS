#include <nitro/types.h>
#include "libs/GameSpy/common/gsRC4.h"

#pragma thumb on

void swap_byte(u8 *p0, u8 *p1) {
    s32 t0 = *(u8 *)p0;
    *(u8 *)p0 = *(u8 *)p1;
    *(u8 *)p1 = t0;
}

void RC4Init(RC4Context *st, const u8 *key, s32 keyLen) {
    u8 j = 0;
    s32 i;
    u8 k = 0;
    if (key == 0 || keyLen == 0) {
        return;
    }
    st->x = 0;
    st->y = 0;
    for (i = 0; i < 256; i++) {
        st->state[i] = i;
    }
    for (i = 0; i < 256; i++) {
        j = j + st->state[i] + key[k];
        swap_byte(st->state + i, st->state + j);
        k = (k + 1) % keyLen;
    }
}

void RC4Encrypt(RC4Context *st, const u8 *in, u8 *out, s32 len) {
    s32 i;
    u8 y;
    u8 x;
    for (i = 0; i < len; i++) {
        y = st->y;
        st->x++;
        x = *(volatile u8 *)&st->x;
        st->y = y + st->state[x];
        swap_byte(st->state + x, st->state + *(volatile u8 *)&st->y);
        out[i] = in[i] ^ st->state[(u8)(st->state[st->x] + st->state[st->y])];
    }
}

#pragma thumb reset

