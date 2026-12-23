#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x84];
    u32 keys[(0x480 - 0x84) / 4];
    s32 nkeys;
} UnkStruct_020b3e5c;

void SBReleaseStr(UnkStruct_020b3e5c *o, u32 key);

void FreePopularValues(UnkStruct_020b3e5c *o) {
    int i;
    for (i = 0; i < o->nkeys; i++) {
        SBReleaseStr(o, o->keys[i]);
    }
    o->nkeys = 0;
}

#pragma thumb reset
