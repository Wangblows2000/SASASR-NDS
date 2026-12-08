#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 x;
    u8 y;
    u8 s[256];
} UnkRc4_0209d8e8;

void func_0209d8dc(u8 *a, u8 *b);

void func_0209d8e8(UnkRc4_0209d8e8 *st, const u8 *key, s32 keyLen) {
    u8 j = 0;
    s32 i;
    u8 k = 0;
    if (key == 0 || keyLen == 0) {
        return;
    }
    st->x = 0;
    st->y = 0;
    for (i = 0; i < 256; i++) {
        st->s[i] = i;
    }
    for (i = 0; i < 256; i++) {
        j = j + st->s[i] + key[k];
        func_0209d8dc(st->s + i, st->s + j);
        k = (k + 1) % keyLen;
    }
}

#pragma thumb reset
