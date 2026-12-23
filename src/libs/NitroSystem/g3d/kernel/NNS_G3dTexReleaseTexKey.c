#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u32 key0;
    u16 size0;
    u16 padE;
    u16 flags0;
    u16 pad12;
    u32 ofs0;
    u32 key1;
    u16 size1;
    u16 pad1E;
    u16 flags1;
} UnkTex_020c5a34;

void NNS_G3dTexReleaseTexKey(UnkTex_020c5a34 *t, u32 *key0, u32 *key1) {
    if (key0 != NULL) {
        t->flags0 &= ~1;
        *key0 = t->key0;
        t->key0 = 0;
    }
    if (key1 != NULL) {
        t->flags1 &= ~1;
        *key1 = t->key1;
        t->key1 = 0;
    }
}

#pragma thumb reset
