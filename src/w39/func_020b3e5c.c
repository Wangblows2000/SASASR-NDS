#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x84];
    u32 keys[(0x480 - 0x84) / 4];
    s32 nkeys;
} UnkStruct_020b3e5c;

void func_020b3830(UnkStruct_020b3e5c *o, u32 key);

void func_020b3e5c(UnkStruct_020b3e5c *o) {
    int i;
    for (i = 0; i < o->nkeys; i++) {
        func_020b3830(o, o->keys[i]);
    }
    o->nkeys = 0;
}

#pragma thumb reset
