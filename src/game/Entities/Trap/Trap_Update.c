// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_02035530 {
    fx32 x, y, z;
};

struct Trk_02035530 {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    u8 padc[0x10 - 0xc];
    s32 f10;
    u8 pad14[0x64 - 0x14];
    u8 f64;
    u8 pad65[0x98 - 0x65];
    u8 f98;
    u8 pad99[0x9c - 0x99];
    s32 f9c;
};

struct Sub40_02035530 {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x10 - 5];
    Trk_02035530 *f10;
};

struct Obj_02035530 {
    u8 pad0[4];
    Vec_02035530 pos;
    u8 pad10[0x40 - 0x10];
    Sub40_02035530 *f40;
    u8 pad44[0xc8 - 0x44];
    fx32 fc8;
    Vec_02035530 fcc;
    u8 padd8[0x130 - 0xd8];
    fx32 f130;
    u8 pad134[0x138 - 0x134];
    s32 f138;
    s32 f13c;
    u8 pad140[0x144 - 0x140];
    s32 f144;
    u8 pad148[0x150 - 0x148];
    u8 f150;
    u8 f151;
    u8 f152;
    u8 pad153;
    s32 f154;
};

struct Ent_02035530 {
    u8 pad0[4];
    Vec_02035530 pos;
    u8 pad10[0x814 - 0x10];
    s32 f814;
    u8 pad818[0x834 - 0x818];
    s32 f834;
    u8 pad838[0x83c - 0x838];
    s32 f83c;
    u8 pad840[0x898 - 0x840];
    s32 f898;
    u8 pad89c[0x8a4 - 0x89c];
    s32 f8a4;
    u8 pad8a8[0x94c - 0x8a8];
    s32 f94c;
    u8 pad950[0x958 - 0x950];
    s32 f958;
};

struct Hnd_02035530 {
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
    virtual void v14();
    virtual BOOL v15(Ent_02035530 *e, Obj_02035530 *o);
    virtual void v16(Obj_02035530 *o, Ent_02035530 *e);
};

struct G6c_02035530 {
    u8 pad0[0x60];
    Hnd_02035530 *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    u8 pad778[0x77c - 0x778];
    s32 f77c;
};

struct Sub64_02035530 {
    u8 pad0[0xec];
    u8 fec[4];
};

struct G64_02035530 {
    u8 pad0[0x174];
    Sub64_02035530 sub;
    u8 pad264[0xbcc - 0x264];
    u8 fbcc;
};

struct Snd_02035530 {
    u32 k0;
    u32 k1;
    u8 pad8[0x1c - 8];
};

struct Tab_02035530 {
    u32 f0;
    fx32 f4;
    u8 pad8[0x18 - 8];
};

extern "C" {
extern s32 data_021071ac[];
extern Snd_02035530 kTrapSounds[];
extern Tab_02035530 kCharacters[];
extern void *gAudioManager;
extern G6c_02035530 *gRace;
extern G64_02035530 *gGameData;
extern Ent_02035530 *gRacers[];
void Trap_Reset(Obj_02035530 *o);
void AnimPlayer_PlayDefault(void *p, s32 v);
void AnimPlayer_Play(void *, s32, s32, s32, s32, s32);
void Trap_UpdateEnemy(Obj_02035530 *o);
void Trap_UpdatePopup(Obj_02035530 *o);
void Trap_UpdateObstacle(Obj_02035530 *o);
void Racer_UpdateNearestTrap(Ent_02035530 *e, Obj_02035530 *o);
fx32 FX_Mul(fx32 a, fx32 b);
fx32 VEC_Distance(const Vec_02035530 *a, const Vec_02035530 *b);
void SaveData_IncrementU32(Sub64_02035530 *a, u8 *b);
void Trap_Destroy(Obj_02035530 *o, Ent_02035530 *e);
void AudioManager_PlayEffect2D(void *, u32);
void AudioManager_PlayEffect3D(void *, u32, Vec_02035530 *);
void VEC_Normalize(const Vec_02035530 *a, Vec_02035530 *b);
void Racer_SpinOutFromNormal(Ent_02035530 *e, Vec_02035530 *v, s32 *k);
void Racer_FlipOut(Ent_02035530 *e);
void Model_UpdateAnims(Sub40_02035530 *s);
void Trap_Update(Obj_02035530 *o);
}

static inline BOOL Done_02035530(Trk_02035530 *t)
{
    return (t->f8 == t->f9c || (t->f10 == 2 && t->f4 == 1)) && t->f64 == 0 && t->f98 == 0;
}

static inline void PlayAt_02035530(u32 key, const Vec_02035530 *pp)
{
    Vec_02035530 v;
    v.x = pp->x;
    v.y = pp->y;
    v.z = pp->z;
    AudioManager_PlayEffect3D(gAudioManager, key, &v);
}

static inline void Play_02035530(u32 key, Ent_02035530 *src)
{
    if (src == 0) {
        AudioManager_PlayEffect2D(gAudioManager, key);
    } else {
        PlayAt_02035530(key, &src->pos);
    }
}

static inline fx32 AbsDiff_02035530(fx32 a, fx32 b)
{
    b = a - b;
    return b < 0 ? -b : b;
}

static inline void SetTrk_02035530(Sub64_02035530 *s) { SaveData_IncrementU32(s, s->fec); }
static inline Sub64_02035530 *Sub_02035530(void)
{
    return &gGameData->sub;
}

static inline void VSub_02035530(s32 *o, const Vec_02035530 *a, const Vec_02035530 *b)
{
    fx32 rz = a->z - b->z;
    fx32 ry = a->y - b->y;
    fx32 rx = a->x - b->x;
    o[0] = rx;
    o[1] = ry;
    o[2] = rz;
}

static inline BOOL IsK_02035530(Ent_02035530 *e)
{
    return e->f814 == 2 || e->f814 == 1;
}

static inline void Norm_02035530(Vec_02035530 *o, const Vec_02035530 *v)
{
    Vec_02035530 d;
    d.x = v->x;
    d.y = v->y;
    d.z = v->z;
    VEC_Normalize(&d, &d);
    *o = d;
}

static inline void Push_02035530(Ent_02035530 *e, const Vec_02035530 *pos)
{
    s32 k = 0x8000;
    Vec_02035530 t;
    Vec_02035530 a;
    VSub_02035530((s32 *)&t, &e->pos, pos);
    Norm_02035530(&a, &t);
    Racer_SpinOutFromNormal(e, &a, &k);
}

#define ABS_(x) ((x) < 0 ? -(x) : (x))
#define MAX_(a, b) ((a) >= (b) ? (a) : (b))

#pragma thumb on

void Trap_Update(Obj_02035530 *o)
{
    if (o->f151) {
        if (o->f40->f4) {
            Trk_02035530 *t = o->f40->f10;
            if ((t->f8 == t->f9c || (t->f10 == 2 && t->f4 == 1)) && t->f64 == 0 && t->f98 == 0) {
                o->f40->f4 = 0;
                o->f154 = 0x168;
            }
        }
        if (o->f40->f4 == 0) {
            if (o->f154 != 0)
                o->f154--;
            if (o->f154 == 0) {
                o->f151 = 0;
                Trap_Reset(o);
                if (o->f40->f10 != 0)
                    AnimPlayer_PlayDefault(o->f40->f10, 0);
                o->f40->f4 = 1;
                o->f152 = 1;
                if (o->f13c == 0x12)
                    AnimPlayer_Play(o->f40->f10, o->f144, 0, 0x1000, 0, 0);
            }
        }
    } else {
        switch (o->f138) {
        case 1:
            Trap_UpdateEnemy(o);
            break;
        case 0:
            Trap_UpdatePopup(o);
            break;
        case 2:
            Trap_UpdateObstacle(o);
            break;
        }
        if ((u32)(o->f13c - 0x10) <= 1) {
            o->f130 += 0x2000;
            if (o->f130 > data_021071ac[0x15])
                o->f130 = 0;
            o->pos = o->fcc;
            o->pos.y += o->f130;
        }
        if (o->f13c == 0x12)
            o->f150 = Done_02035530(o->f40->f10);
        if (o->f150 != 0) {
            Vec_02035530 pos;
            BOOL hit;
            s32 i;
            pos.x = o->pos.x;
            pos.y = o->pos.y;
            pos.z = o->pos.z;
            hit = FALSE;
            for (i = 0; i < gRace->f774; i++) {
                Ent_02035530 *e = gRacers[i];
                fx32 d, dy, dz, r;
                Racer_UpdateNearestTrap(e, o);
                d = AbsDiff_02035530(pos.x, e->pos.x);
                dy = AbsDiff_02035530(pos.y, e->pos.y);
                dz = AbsDiff_02035530(pos.z, e->pos.z);
                d = MAX_(d, MAX_(dy, dz));
                r = FX_Mul(0xc00, kCharacters[e->f83c].f4) + o->fc8;
                if (r > d && r > VEC_Distance(&pos, &e->pos)) {
                    hit = TRUE;
                    e->f898++;
                    if ((IsK_02035530(e) || e->f94c > 0 || e->f958 > 0) && o->f138 != 3 && gGameData->fbcc == 0) {
                        gRace->f60->v16(o, e);
                        if (e->f834 == 0)
                            SetTrk_02035530(Sub_02035530());
                        Trap_Destroy(o, e);
                        if (e->f94c > 0) {
                            s32 v = e->f94c;
                            if (v > 0x10)
                                v = 0x10;
                            e->f94c = v;
                        }
                    } else if (*(volatile s32 *)&e->f814 != 3 && o->f152 == 0 && gRace->f77c == 2) {
                        Play_02035530(kTrapSounds[o->f13c].k1, e);
                        if (o->f144 != 0 && o->f13c != 0xa && o->f13c != 0x12)
                            AnimPlayer_Play(o->f40->f10, o->f144, 0, 0x1000, 0, 0);
                        if (!gRace->f60->v15(e, o)) {
                            if (o->f138 == 0 || o->f138 == 2) {
                                Push_02035530(e, &pos);
                            } else if (o->f138 == 3) {
                                e->f8a4++;
                                Push_02035530(e, &pos);
                            } else if (o->f13c == 0x12) {
                                Push_02035530(e, &pos);
                                Trap_Destroy(o, e);
                            } else {
                                Racer_FlipOut(e);
                            }
                        }
                    }
                }
            }
            o->f152 = hit;
        } else {
            o->f152 = 0;
        }
    }
    Model_UpdateAnims(o->f40);
}

#pragma thumb reset
