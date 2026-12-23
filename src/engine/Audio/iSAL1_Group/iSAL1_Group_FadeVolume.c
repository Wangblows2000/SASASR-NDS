#include <nitro/types.h>

typedef struct {
    u8 pad0[0x84];
    u16 f84;
    u16 f86;
    s16 f88;
} UnkStruct_02058e7c;

#pragma thumb on
s32 iSAL1_Group_FadeVolume(UnkStruct_02058e7c *o, u16 v, s32 n) {
    o->f86 = v;
    if (n == 0) {
        o->f84 = v;
    } else {
        o->f88 = -(o->f84 - o->f86) / n;
    }
    return 0;
}
#pragma thumb reset
