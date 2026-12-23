#include <nitro/types.h>

typedef struct {
    u8 pad0[0x7c];
    s32 f7c;
} UnkStruct_func_02058c18;

s32 iSAL1_PlaybackItem_ApplyVolume(UnkStruct_func_02058c18 *o);

#pragma thumb on
s32 iSAL1_Channel_ApplyVolume(UnkStruct_func_02058c18 *o) {
    s32 r = iSAL1_PlaybackItem_ApplyVolume(o);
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
