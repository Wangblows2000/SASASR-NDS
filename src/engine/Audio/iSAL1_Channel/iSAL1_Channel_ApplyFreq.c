#include <nitro/types.h>

typedef struct {
    u8 pad0[0x7c];
    s32 f7c;
} UnkStruct_func_02058c4c;

s32 iSAL1_PlaybackItem_ApplyFreq(UnkStruct_func_02058c4c *o);

#pragma thumb on
s32 iSAL1_Channel_ApplyFreq(UnkStruct_func_02058c4c *o) {
    s32 r = iSAL1_PlaybackItem_ApplyFreq(o);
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
    return 0;
}
#pragma thumb reset
