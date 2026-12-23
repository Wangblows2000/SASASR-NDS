#include <nitro/types.h>

typedef struct Vec_02036000 {
    fx32 x, y, z;
} Vec_02036000;

typedef struct Src_02036000 {
    u8 pad0[4];
    Vec_02036000 pos;
} Src_02036000;

typedef struct Snd_02036000 {
    u32 k0;
    u32 k1;
    u8 pad8[0x1c - 8];
} Snd_02036000;

typedef struct SndKey_02036000 {
    u32 k;
    u8 pad4[0x1c - 4];
} SndKey_02036000;

typedef struct Sub40_02036000 {
    u8 pad0[0x10];
    void *f10;
} Sub40_02036000;

typedef struct Obj_02036000 {
    u8 pad0[0x40];
    Sub40_02036000 *f40;
    u8 pad44[0x12c - 0x44];
    s32 f12c;
    fx32 f130;
    fx32 f134;
    u8 pad138[4];
    s32 f13c;
    u8 pad140[4];
    s32 f144;
    u8 pad148[0x150 - 0x148];
    u8 f150;
} Obj_02036000;


extern s32 data_021071ac[];
extern Snd_02036000 data_020ec528[];
extern SndKey_02036000 data_020ec52c[];
extern void *gAudioManager;

void AnimPlayer_Play(void *, s32, s32, s32, s32, s32);
void AudioManager_PlayEffect2D(void *, u32);
void AudioManager_PlayEffect3D(void *, u32, Vec_02036000 *);
void Trap_UpdatePopup(Obj_02036000 *o);

static inline void Play_02036000(u32 key, Src_02036000 *src)
{
    if (src == 0) {
        AudioManager_PlayEffect2D(gAudioManager, key);
    } else {
        Vec_02036000 v;
        const Vec_02036000 *pp = &src->pos;
        v.x = pp->x;
        v.y = pp->y;
        v.z = pp->z;
        AudioManager_PlayEffect3D(gAudioManager, key, &v);
    }
}

#pragma thumb on

void Trap_UpdatePopup(Obj_02036000 *o)
{
    if (o->f12c != 0) {
        o->f12c--;
    }
    if (o->f12c == 0 && o->f130 <= data_021071ac[5]) {
        o->f134 = 0xf000;
        o->f130 = 0;
        o->f12c = 200;
        AnimPlayer_Play(o->f40->f10, o->f144, 0, 0x1000, 0, 0);
        Play_02036000(data_020ec528[o->f13c].k0, 0);
    }
    if (o->f130 >= data_021071ac[10]) {
        o->f130 = *(volatile fx32 *)&o->f130 + o->f134;
        o->f134 -= 0x4cd;
        if (o->f130 <= data_021071ac[9]) {
            Play_02036000(data_020ec52c[o->f13c].k, 0);
        }
    }
    o->f150 = 0;
}

#pragma thumb reset
