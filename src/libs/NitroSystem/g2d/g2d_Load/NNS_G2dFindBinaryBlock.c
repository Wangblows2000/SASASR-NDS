#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020c1360_E {
    u32 key;
    u32 size;
} UnkStruct_020c1360_E;

typedef struct UnkStruct_020c1360 {
    u8 pad0[0xc];
    u16 off;
    u16 n;
} UnkStruct_020c1360;

UnkStruct_020c1360_E *NNS_G2dFindBinaryBlock(UnkStruct_020c1360 *s, u32 key) {
    UnkStruct_020c1360_E *e = (UnkStruct_020c1360_E *)((u8 *)s + s->off);
    u16 i;
    for (i = 0; i < s->n; i++) {
        if (e->key == key) {
            return e;
        }
        e = (UnkStruct_020c1360_E *)((u8 *)e + e->size);
    }
    return 0;
}

#pragma thumb reset
