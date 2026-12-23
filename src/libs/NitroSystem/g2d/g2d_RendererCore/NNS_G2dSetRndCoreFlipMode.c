#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020c4340 {
    u8 pad0[0x24];
    u32 flags;
} UnkStruct_020c4340;

void NNS_G2dSetRndCoreFlipMode(UnkStruct_020c4340 *o, BOOL a, BOOL b) {
    if (a) {
        o->flags |= 1;
    } else {
        o->flags &= ~1;
    }
    if (b) {
        o->flags |= 2;
    } else {
        o->flags &= ~2;
    }
}

#pragma thumb reset
