#include <nitro/types.h>

typedef struct {
    u8 pad0[0x30];
    fx32 f30;
} UnkEntry_0205a2a0;

typedef struct {
    u8 pad0[0x34];
    UnkEntry_0205a2a0 *f34;
    u8 pad38[0x5c];
    s8 f94;
    u8 pad95[7];
    u32 f9c;
} UnkStruct_0205a2a0;

s32 iSAL1_Channel_ApplyFreq(UnkStruct_0205a2a0 *o);
void iSAL1_PlaybackItem_GetFinalFrequency(fx32 *out, UnkStruct_0205a2a0 *o);
fx32 FX_Mul(fx32 a, fx32 b);
void SND_SetChannelTimer(s32 mask, u32 v);

#pragma thumb on
s32 iSAL1_Channel_DS_ApplyFreq(UnkStruct_0205a2a0 *o) {
    fx32 t;
    s32 r = iSAL1_Channel_ApplyFreq(o);
    if (r != 0) {
        return r;
    }
    iSAL1_PlaybackItem_GetFinalFrequency(&t, o);
    o->f9c = 0xffb0ff / (FX_Mul(o->f34->f30, t) >> 12);
    if (o->f9c < 0x10) {
        o->f9c = 0x10;
    } else if (o->f9c > 0xffff) {
        o->f9c = 0xffff;
    }
    SND_SetChannelTimer(1 << o->f94, o->f9c);
    return 0;
}
#pragma thumb reset
