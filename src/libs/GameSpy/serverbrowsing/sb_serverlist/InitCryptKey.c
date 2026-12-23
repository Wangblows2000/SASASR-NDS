#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x54];
    s8 name[0x74 - 0x54];
    s8 buf[8];
} UnkStruct_020b3f40;

u32 strlen(const s8 *s);
void GOACryptInit(void *h, s8 *buf, int n);

void InitCryptKey(UnkStruct_020b3f40 *o, const s8 *key, int n) {
    int len = strlen(o->name);
    s8 *s = o->name;
    int i;
    for (i = 0; i < n; i++) {
        o->buf[(s[i % len] * i) % 8] ^= (s8)(o->buf[i % 8] ^ key[i]);
    }
    GOACryptInit((u8 *)o + 0x6c0, o->buf, 8);
}

#pragma thumb reset
