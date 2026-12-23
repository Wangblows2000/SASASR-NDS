#include <nitro/types.h>

typedef struct {
    u8 pad0[0x38];
    s8 f38;
    u8 pad39[0x43];
    s32 f7c;
} UnkStruct_func_02058cc4;

s32 iSAL1_PlaybackItem_ApplyPan(UnkStruct_func_02058cc4 *o);

#pragma thumb on
s32 iSAL1_Channel_ApplyPan(UnkStruct_func_02058cc4 *o) {
    s32 r = iSAL1_PlaybackItem_ApplyPan(o);
    if (r != 0) {
        return r;
    }
    switch (o->f7c) {
    case 0:
    case 1:
        return 1;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    switch (o->f38) {
    case 1:
    case 2:
    case 3:
        return 1;
    }
    return 0;
}
#pragma thumb reset
