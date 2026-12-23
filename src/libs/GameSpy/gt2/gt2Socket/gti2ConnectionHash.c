#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    u16 b;
} UnkStruct_020aebc8;

u32 gti2ConnectionHash(UnkStruct_020aebc8 **pp, u32 n) {
    UnkStruct_020aebc8 *e = *pp;
    return (e->a * e->b) % n;
}

#pragma thumb reset
