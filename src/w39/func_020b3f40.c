#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x54];
    s8 name[0x74 - 0x54];
    s8 buf[8];
} UnkStruct_020b3f40;

u32 func_020e378c(const s8 *s);
void func_020b1ff8(void *h, s8 *buf, int n);

void func_020b3f40(UnkStruct_020b3f40 *o, const s8 *key, int n) {
    int len = func_020e378c(o->name);
    s8 *s = o->name;
    int i;
    for (i = 0; i < n; i++) {
        o->buf[(s[i % len] * i) % 8] ^= (s8)(o->buf[i % 8] ^ key[i]);
    }
    func_020b1ff8((u8 *)o + 0x6c0, o->buf, 8);
}

#pragma thumb reset
