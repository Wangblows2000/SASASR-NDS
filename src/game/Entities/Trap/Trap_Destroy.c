// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_020353c0 {
    fx32 x, y, z;
};

struct Blk_020353c0 {
    u32 w[9];
};

struct Src_020353c0 {
    u8 pad0[4];
    Vec_020353c0 pos;
    Blk_020353c0 blk;
    u8 pad34[0x834 - 0x34];
    s32 f834;
    u8 pad838[0x83c - 0x838];
    s32 f83c;
};

struct Child_020353c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(s32);
    Vec_020353c0 pos;
    Blk_020353c0 blk;
};

struct Sub40_020353c0 {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x10 - 5];
    void *f10;
};

struct Obj_020353c0 {
    u8 pad0[4];
    Vec_020353c0 pos;
    u8 pad10[0x40 - 0x10];
    Sub40_020353c0 *f40;
    u8 pad44[0x13c - 0x44];
    s32 f13c;
    u8 pad140[0x148 - 0x140];
    s32 f148;
    Child_020353c0 *f14c;
    u8 f150;
    u8 f151;
    u8 pad152[2];
    s32 f154;
};

struct Snd_020353c0 {
    u32 k0;
    u8 pad4[0x1c - 4];
};

struct Ent_020353c0 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[0x28 - 0x20];
};

struct Mode_020353c0 {
    s32 idx;
    u8 pad4[8];
    Ent_020353c0 *tab;
};

struct Sub_020353c0 {
    u8 pad0[0xf3];
    u8 ff3;
    u8 ff4;
};

struct G_020353c0 {
    u8 pad0[0x174];
    Sub_020353c0 sub;
};

extern "C" {
extern Snd_020353c0 kTrapSounds[];
extern void *gAudioManager;
extern Mode_020353c0 *gTrackTable;
extern G_020353c0 *gGameData;
void AnimPlayer_Play(void *, s32, s32, s32, s32, s32);
void AudioManager_PlayEffect2D(void *, u32);
void AudioManager_PlayEffect3D(void *, u32, Vec_020353c0 *);
void SaveData_IncrementU8(Sub_020353c0 *, u8 *);
void SaveData_UnlockChallenge(Sub_020353c0 *, s32);
void Trap_Destroy(Obj_020353c0 *o, Src_020353c0 *src);
}

static inline void Play_020353c0(u32 key, Src_020353c0 *src)
{
    if (src == 0) {
        AudioManager_PlayEffect2D(gAudioManager, key);
    } else {
        Vec_020353c0 v;
        const Vec_020353c0 *pp = &src->pos;
        v.x = pp->x;
        v.y = pp->y;
        v.z = pp->z;
        AudioManager_PlayEffect3D(gAudioManager, key, &v);
    }
}

static inline Ent_020353c0 *Cur_020353c0(void)
{
    return &gTrackTable->tab[gTrackTable->idx];
}

#pragma thumb on

static inline void Upd3_020353c0(Sub_020353c0 *s)
{
    SaveData_IncrementU8(s, &s->ff3);
    if (s->ff3 >= 0xd)
        SaveData_UnlockChallenge(s, 0x2e);
}

static inline void Upd4_020353c0(Sub_020353c0 *s)
{
    SaveData_IncrementU8(s, &s->ff4);
    if (s->ff4 >= 10)
        SaveData_UnlockChallenge(s, 0x30);
}

void Trap_Destroy(Obj_020353c0 *o, Src_020353c0 *src)
{
    Play_020353c0(kTrapSounds[o->f13c].k0, src);
    if (o->f13c == 0 && src->f834 == 0 && src->f83c == 0xd && Cur_020353c0()->f18 == 1 && Cur_020353c0()->f1c == 0) {
        Upd3_020353c0(&gGameData->sub);
    } else if ((u32)(o->f13c - 10) <= 1 && src->f834 == 0 && src->f83c == 0x10 && Cur_020353c0()->f18 == 6 && Cur_020353c0()->f1c == 1) {
        Upd4_020353c0(&gGameData->sub);
    }
    if (o->f14c != 0) {
        o->f14c->pos = o->pos;
        o->f14c->blk = src->blk;
        o->f14c->v14(1);
    }
    if (o->f148 != 0) {
        AnimPlayer_Play(o->f40->f10, o->f148, 2, 0x1000, 0, 0);
        o->f151 = 1;
    } else {
        o->f40->f4 = 0;
        o->f154 = 0x168;
        o->f151 = 1;
    }
}

#pragma thumb reset
