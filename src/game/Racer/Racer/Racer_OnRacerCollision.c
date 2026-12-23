// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

struct Vec_02027f0c {
    fx32 x, y, z;
    Vec_02027f0c() {}
    Vec_02027f0c(const Vec_02027f0c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02027f0c &operator=(const Vec_02027f0c &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct UnkSub764_02027f0c {
    u8 pad0[0x114];
    s32 f114;
};

struct UnkRacer_02027f0c {
    u8 pad0[0x4];
    Vec_02027f0c pos;
    u8 pad10[0x70c];
    fx32 f71c;
    u8 pad720[0xc];
    s32 f72c;
    u8 pad730[0x34];
    UnkSub764_02027f0c *f764;
    u8 pad768[0x4c];
    u8 f7b4[4];
    u8 pad7b8[0x5c];
    s32 f814;
    u8 pad818[0x1c];
    s32 f834;
    u8 pad838[0x4];
    s32 f83c;
    u8 pad840[0x1a];
    u8 f85a;
    u8 pad85b[0x11];
    s32 f86c;
    u8 pad870[0x2c];
    s32 f89c;
    s32 f8a0;
    u8 pad8a4[0x1c];
    u8 f8c0;
    u8 pad8c1[0x4f];
    Vec_02027f0c f910;
    s32 f91c;
    u8 pad920[0x8];
    s32 f928;
    u8 pad92c[0x4];
    s32 f930;
    u8 pad934[0x18];
    s32 f94c;
    u8 pad950[0x4];
    s32 f954;
    s32 f958;
    u8 pad95c[0x4];
    s32 f960;
    u8 pad964[0x18];
    u8 f97c;
    u8 pad97d[0x3];
    s32 f980;
    u8 pad984[0x38];
    u8 f9bc;
    u8 pad9bd[0x3];
    struct UnkRacer_02027f0c *f9c0;
    s32 f9c4;
    s32 f9c8;
    s32 f9cc;
    u8 pad9d0[0x90];
    fx32 fa60[3];
    u8 pada6c[0x3c];
    s32 faa8;
    u8 padaac[0x20];
    u8 facc;
};

struct UnkSub_02027f0c {
    u8 pad0[0xf0];
    u8 ff0;
};

struct UnkG64_02027f0c {
    u8 pad0[0x174];
    UnkSub_02027f0c sub;
};

struct UnkG24_02027f0c {
    u8 pad0[0x24];
    UnkRacer_02027f0c *f24;
};

class UnkHud_02027f0c {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34(UnkRacer_02027f0c *a, UnkRacer_02027f0c *b);
};

struct UnkG6c_02027f0c {
    u8 pad0[0x48];
    UnkG24_02027f0c *f48;
    u8 pad4c[0x60 - 0x4c];
    UnkHud_02027f0c *f60;
    u8 pad64[0x77c - 0x64];
    s32 f77c;
};

struct UnkDisp_02027f0c {
    u8 pad0[0x12];
    u8 f12;
};

struct UnkTune_02027f0c {
    u8 pad0[0x28];
    fx32 f28;
    fx32 f2c;
    fx32 f30;
};

struct UnkOpt_02027f0c {
    u8 pad0[0x14];
    s32 f14;
};

extern "C" {
extern UnkG6c_02027f0c *gRace;
extern UnkG64_02027f0c *gGameData;
extern void *data_027e018c;
extern UnkDisp_02027f0c *gScreenFade;
extern void *gAudioManager;
extern UnkTune_02027f0c data_02105d50;
extern UnkOpt_02027f0c sRacerShared;
extern u8 *gRaceResults;
extern u32 kRivals[];
extern u32 data_020ec3f8[];

void STAudio_Play(u32 id, s32 a, s32 b);
void ScreenFade_FadeTo(UnkDisp_02027f0c *d, s32 a, s32 b, s32 c);
void Racer_SetDriveState(UnkRacer_02027f0c *r, s32 a);
void RacerCounters_Add(void *p, s32 a, s32 b);
void RacerAnimator_PlayFlipOut(UnkSub764_02027f0c *p);
void AudioManager_PlayEffect3D(void *p, u32 key, Vec_02027f0c *v);
void Rumble_PlayHeavyHit(void);
void Racer_PlayAttackVoice(UnkRacer_02027f0c *self, UnkRacer_02027f0c *other);
void SaveData_UnlockChallenge(UnkSub_02027f0c *p, s32 id);
s32 NetManager_GetLinkType(void *p);
void SaveData_IncrementU8(UnkSub_02027f0c *p, u8 *q);
void Racer_JoltBody(UnkRacer_02027f0c *r);
}

static inline fx32 FxMul_02027f0c(fx32 a, fx32 b) {
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Set_02027f0c(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline Vec_02027f0c Scale_02027f0c(const Vec_02027f0c &a, fx32 k)
{
    Vec_02027f0c r;
    Set_02027f0c((s32 *)&r, FxMul_02027f0c(a.x, k), FxMul_02027f0c(a.y, k), FxMul_02027f0c(a.z, k));
    return r;
}

static inline void Update_02027f0c(UnkSub_02027f0c *s) {
    SaveData_IncrementU8(s, &s->ff0);
    if (s->ff0 >= 0x28)
        SaveData_UnlockChallenge(s, 0x15);
}

static inline void Hit_02027f0c(UnkRacer_02027f0c *r)
{
    Vec_02027f0c v;
    Racer_SetDriveState(r, 3);
    RacerCounters_Add(r->f7b4, 4, 1);
    r->f85a = 0;
    r->f8c0 = 0;
    RacerAnimator_PlayFlipOut(r->f764);
    v.x = r->pos.x;
    v.y = r->pos.y;
    v.z = r->pos.z;
    AudioManager_PlayEffect3D(gAudioManager, 0x37a1f99a, &v);
}

static inline BOOL IsA_02027f0c(UnkSub764_02027f0c *p)
{
    return p->f114 == 0 || p->f114 == 3;
}

static inline BOOL IsB_02027f0c(UnkRacer_02027f0c *o)
{
    if (o->f958 > 0)
        return TRUE;
    if (!IsA_02027f0c(o->f764))
        return TRUE;
    if (o->f89c > 0)
        return TRUE;
    return FALSE;
}

static inline u32 Find_02027f0c(s32 key)
{
    u32 i;
    for (i = 0; i < 20; i++) {
        if (key == kRivals[i * 2])
            return data_020ec3f8[i * 2];
    }
    return 0;
}

#pragma thumb on

extern "C" void Racer_OnRacerCollision(UnkRacer_02027f0c *o, UnkRacer_02027f0c *r, const Vec_02027f0c *vel, bool flag) {
    o->f9bc = 1;
    if (o->facc == 0) {
        o->f9c4 = o->faa8;
        o->f9c0 = r;
    }
    if (o->f834 == 0) {
        STAudio_Play(0xb5bf0982, 0, 0);
    }
    if (o->f958 > 0) {
        switch (o->f83c) {
        case 9:
        case 13:
        case 14:
        case 15:
            if (r->f960 <= 0) {
                r->f960 = 300;
            }
            return;
        case 18:
            if (r->f97c == 0) {
                if (gRace->f48->f24 == r) {
                    gScreenFade->f12 = 1;
                    ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, 0x2000);
                }
                r->f97c = 1;
                r->f980 = 30;
            }
            return;
        case 1: {
            Hit_02027f0c(r);
            if (r->f930 == 0) {
                if (gRace->f77c == 2) {
                    r->f928 += 1000;
                    if (r->f928 > 10000) {
                        r->f928 = 10000;
                    }
                    if (r->f928 < 0) {
                        r->f928 = 0;
                    }
                }
                r->f930 = 60;
            }
            if (gRace->f48->f24 == r) {
                Rumble_PlayHeavyHit();
            }
            r->fa60[0] = FxMul_02027f0c(r->fa60[0], data_02105d50.f28);
            r->fa60[1] = FxMul_02027f0c(r->fa60[1], data_02105d50.f28);
            r->fa60[2] = FxMul_02027f0c(r->fa60[2], data_02105d50.f28);
            r->f954 = 300;
            return;
        }
        }
    }
    if (flag && o->f814 != 1 && o->f814 != 4 && o->f814 != 3 && !IsB_02027f0c(o)) {
        if (o->f94c != 0) {
            s32 v = o->f94c;
            if (v > 16) {
                v = 16;
            }
            o->f94c = v;
        } else {
            Racer_PlayAttackVoice(r, o);
            if (r->f834 == 0) {
                u32 v = Find_02027f0c(r->f83c);
                if (v == (u32)o->f83c)
                    r->f9c8++;
                if (r->f764->f114 == 3) {
                    if (++r->f9cc == 3)
                        SaveData_UnlockChallenge(&gGameData->sub, 0x20);
                }
                if (NetManager_GetLinkType(data_027e018c) && gRaceResults[0x34c]) {
                    Update_02027f0c(&gGameData->sub);
                }
            }
            Hit_02027f0c(o);
            if (o->f930 == 0) {
                if (gRace->f77c == 2) {
                    o->f928 += 1000;
                    if (o->f928 > 10000) {
                        o->f928 = 10000;
                    }
                    if (o->f928 < 0) {
                        o->f928 = 0;
                    }
                }
                o->f930 = 60;
            }
            if (gRace->f48->f24 == o) {
                Rumble_PlayHeavyHit();
            }
            if (o->f834 != 1) {
                o->f89c = 0xb4;
                o->f8a0 = 0;
            }
            o->fa60[0] = FxMul_02027f0c(o->fa60[0], data_02105d50.f30);
            o->fa60[1] = FxMul_02027f0c(o->fa60[1], data_02105d50.f30);
            o->fa60[2] = FxMul_02027f0c(o->fa60[2], data_02105d50.f30);
            if (sRacerShared.f14 != 0 && r->f814 != 2) {
                r->f91c += 5000;
                if (r->f91c > r->f72c) {
                    r->f91c = r->f72c;
                }
            }
            RacerCounters_Add(r->f7b4, 3, 1);
        }
    } else {
        fx32 s = o->f71c;
        Vec_02027f0c b = Scale_02027f0c(Scale_02027f0c(*vel, data_02105d50.f2c), s);
        o->f910 = b;
        Racer_JoltBody(o);
        if (o->f930 == 0) {
            if (gRace->f77c == 2) {
                o->f928 += 100;
                if (o->f928 > 10000) {
                    o->f928 = 10000;
                }
                if (o->f928 < 0) {
                    o->f928 = 0;
                }
            }
            o->f930 = 60;
        }
    }
    if (flag) {
        gRace->f60->v34(o, r);
    }
    o->f86c = 0;
}

#pragma thumb reset
