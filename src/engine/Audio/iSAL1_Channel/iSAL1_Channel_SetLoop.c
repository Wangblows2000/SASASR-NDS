#include <nitro/types.h>

typedef struct {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad80[4];
    u8 f84;
} UnkStruct_020589c8;

#pragma thumb on
s32 iSAL1_Channel_SetLoop(UnkStruct_020589c8 *o, u8 v) {
    switch (o->f7c) {
    case 0:
    case 1:
    case 2:
        o->f84 = v;
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    return 0x1b;
}
#pragma thumb reset
