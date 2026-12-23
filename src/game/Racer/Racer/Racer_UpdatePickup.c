// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#define I32(o, off) (*(s32 *)((u8 *)(o) + (off)))
#define U8F(o, off) (*(u8 *)((u8 *)(o) + (off)))
#define PTR(o, off) (*(u8 **)((u8 *)(o) + (off)))

struct Vec_0202999c {
    fx32 x, y, z;
    Vec_0202999c(const Vec_0202999c &v) : x(v.x), y(v.y), z(v.z) {}
};
struct Tab3_0202999c { s32 v[3]; };
struct Ent18_0202999c { u32 w[6]; };

extern "C" {
extern u8 *gRace;
extern u8 *data_027e0068;
extern u8 *gGameData;
extern u8 *gRacers[];
extern u8 *gAudioManager;
extern s32 sRacerShared[];
extern const Tab3_0202999c kRocketSpreadAngles;
extern Ent18_0202999c data_02106140[];
extern Ent18_0202999c data_02106144[];
extern u32 data_02105f50[];
extern s32 data_02105dd0[];
extern char data_0210676c[];
extern char data_02106774[];
extern char data_02106464[];

void Racer_PlayPositionVoice(u8 *o, int v);
void ASFXProp_SetState(u8 *p, int state);
BOOL Pickup_IsAllStarAttack(u8 *p);
BOOL Pickup_FiresOnPress(u8 *p);
BOOL Pickup_CanFireBackwards(u8 *p);
void Hud_HideAllStarOverlay(u8 *p);
void RacerAnimator_EndAllStar(u8 *p);
void AudioManager_StopRevengeMusic(u8 *p);
void Racer_ActivateAllStar(u8 *o);
u8 *Race_FindRacerByNetPlayer(u8 *g, s32 id);
u8 *ProjectilePool_Fire(u8 *mgr, u8 *o, int type, int x, u8 *s0, u8 s1, s32 *s3);
void ProjectilePool_AdvanceProjectile(u8 *mgr, u8 *unit, s32 v);
void AudioManager_PlayEffect3D(u8 *mgr, u32 id, Vec_0202999c *pos);
void Racer_SetDriveState(u8 *o, int v);
void STAudio_Play(u32 id, s32 a, s32 b);
void AudioUtil_SNPrintf(char *buf, u32 n, const char *fmt, ...);
void Debug_Printf(const char *fmt, ...);
u32 Audio_HashString(const char *s);
void AudioManager_StartRevengeMusic(u8 *p, u32 h);
void AudioManager_QueueSpeech(u8 *p, const char *s);
u32 AudioUtil_Rand(void);
void SaveData_IncrementU32(u8 *a, u8 *b);
void RacerAnimator_StartAllStar(u8 *p);
void RacerAnimator_PlayAllStarAction(u8 *p);
void RacerAnimator_PlayAllStarAction2(u8 *p);
}

static inline void AddF928_0202999c(u8 *o, s32 d)
{
    if (I32(gRace, 0x77c) == 2) {
        I32(o, 0x928) += d;
        if (I32(o, 0x928) > 10000)
            I32(o, 0x928) = 10000;
        if (I32(o, 0x928) < 0)
            I32(o, 0x928) = 0;
    }
}

static inline s32 FxMulR_0202999c(s32 &a, s32 b)
{
    return (a * b) >> 12;
}
static inline void Boost_0202999c(u8 *o, fx32 m)
{
    s32 t;
    s32 k;
    I32(o, 0x91c) = I32(o, 0x72c);
    k = m;
    if (I32(o, 0x854) < *(s32 *)&k)
        I32(o, 0x854) = k;
    t = FxMulR_0202999c(*(s32 *)&k, I32(o, 0x72c) / 4);
    if (I32(o, 0x91c) < t)
        I32(o, 0x91c) = t;
    Racer_SetDriveState(o, 1);
    if (sRacerShared[5] != 0 && I32(o, 0x814) != 2) {
        I32(o, 0x91c) += 2500;
        if (I32(o, 0x91c) > I32(o, 0x72c))
            I32(o, 0x91c) = I32(o, 0x72c);
    }
    if (I32(o, 0x834) == 0)
        STAudio_Play(0xcb11cc6a, 0, 0);
}

static inline void Announce_0202999c(u8 *o)
{
    u8 d = U8F(o, 0xb9e);
    if (d) {
        char buf2[0x40];
        u32 name = data_02106144[I32(o, 0x83c)].w[0];
        AudioUtil_SNPrintf(buf2, 0x3f, data_02106464, name, name, data_02105f50[3], AudioUtil_Rand() % d);
        AudioManager_QueueSpeech(gAudioManager, buf2);
    }
}

struct Rnd_0202999c { u64 x, a, c; };
static inline u32 Rand_0202999c(Rnd_0202999c *r, u32 max)
{
    r->x = r->a * r->x + r->c;
    if (max != 0)
        return (u32)(((r->x >> 32) * (u64)max) >> 32);
    return (u32)(r->x >> 32);
}

static inline BOOL CanFire_0202999c(u8 *o)
{
    if (I32(o, 0x834) == 2)
        return TRUE;
    if (I32(o, 0x95c) > 0 && I32(o, 0x834) == 1)
        return FALSE;
    if (I32(o, 0x960) > 0)
        return FALSE;
    if (I32(o, 0x908) != 0)
        return FALSE;
    if (I32(o, 0x814) == 3)
        return FALSE;
    return TRUE;
}

#pragma thumb on
extern "C" void Racer_UpdatePickup(u8 *o)
{
    Tab3_0202999c tab;
    char buf[0x40];
    BOOL fire;
    s32 *extra;
    s32 extraV;
    u8 big;
    s32 xoff;
    u8 setTimer;
    u8 *unit;
    s32 cnt;
    u8 *q;
    u8 *tgt;
    s32 i;

    I32(o, 0x8a0)++;
    if (I32(gRace, 0x77c) == 2) {
        if (I32(o, 0x930) > 0)
            I32(o, 0x930)--;
        {
            s32 a = I32(o, 0xb58) - 1;
            s32 b = I32(gRace, 0x774) / 2;
            if (I32(gRace, 0x77c) == 2) {
                I32(o, 0x928) += a - b;
                if (I32(o, 0x928) > 10000)
                    I32(o, 0x928) = 10000;
                if (I32(o, 0x928) < 0)
                    I32(o, 0x928) = 0;
            }
        }
        if (I32(o, 0x934) > 0) {
            if (I32(o, 0x934) > I32(o, 0xb58)) {
                AddF928_0202999c(o, -1000);
                Racer_PlayPositionVoice(o, 1);
            }
            if (I32(o, 0x934) < I32(o, 0xb58)) {
                AddF928_0202999c(o, 1000);
                Racer_PlayPositionVoice(o, 0);
            }
        }
        I32(o, 0x934) = I32(o, 0xb58);
    }

    if (I32(o, 0x958) > 0) {
        I32(o, 0x958)--;
        if (PTR(o, 0x76c) != 0) {
            if (I32(PTR(o, 0x76c), 0x94) == 2) {
                if (I32(o, 0x8c8) + I32(o, 0x8cc) < -61)
                    ASFXProp_SetState(PTR(o, 0x76c), 7);
                if (I32(o, 0x8c8) + I32(o, 0x8cc) > 61)
                    ASFXProp_SetState(PTR(o, 0x76c), 8);
            }
            switch (I32(PTR(o, 0x76c), 0x94)) {
            case 7:
            case 8: {
                s32 s = I32(o, 0x8c8) + I32(o, 0x8cc);
                if (s < 0)
                    s = -s;
                if (s < 61)
                    ASFXProp_SetState(PTR(o, 0x76c), 2);
                break;
            }
            }
        }
        if (I32(o, 0x958) == 0) {
            if (Pickup_IsAllStarAttack(PTR(o, 0x938)) && PTR(PTR(gRace, 0x48), 0x24) == o)
                Hud_HideAllStarOverlay(PTR(gRace, 0x4c));
            I32(o, 0x938) = 0;
            I32(o, 0x878) = 0;
            I32(o, 0x91c) = 0;
            U8F(o, 0x87c) = 0;
            I32(o, 0x928) = 0;
            RacerAnimator_EndAllStar(PTR(o, 0x764));
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState(PTR(o, 0x76c), 5);
            AudioManager_StopRevengeMusic(gAudioManager);
            I32(o, 0x82c) = 0;
            I32(o, 0x824) = 0;
            I32(o, 0x828) = 0;
            if (PTR(o, 0x768) != 0)
                PTR(o, 0x768)[4] = 0;
        }
    }

    if (I32(o, 0x954) > 0)
        I32(o, 0x954)--;
    if (I32(o, 0x95c) > 0)
        I32(o, 0x95c)--;
    if (I32(o, 0x960) > 0)
        I32(o, 0x960)--;
    if (I32(o, 0x964) > 0)
        I32(o, 0x964)--;
    if (I32(o, 0x89c) > 0)
        I32(o, 0x89c)--;

    fire = FALSE;
    if (I32(o, 0x958) > 0 && I32(o, 0x938) == 0x12) {
        if (I32(PTR(o, 0x764), 0x114) == 3) {
            Racer_ActivateAllStar(o);
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState(PTR(o, 0x76c), 2);
        }
    } else if (CanFire_0202999c(o)) {
        if (Pickup_FiresOnPress(PTR(o, 0x938))) {
            if (U8F(o, 0x870) && !U8F(o, 0x87d))
                fire = TRUE;
            else
                fire = FALSE;
        } else if (I32(o, 0x880) > 30 || (U8F(o, 0x87d) && !U8F(o, 0x870))) {
            fire = TRUE;
        } else {
            fire = FALSE;
        }
    }

    extra = 0;
    extraV = 0;
    if (I32(o, 0x834) == 2) {
        extra = (s32 *)(o + 0x888);
        extraV = I32(o, 0x884);
    }
    big = FALSE;
    xoff = 0;
    if (U8F(o, 0x858) && Pickup_CanFireBackwards(PTR(o, 0x938))) {
        xoff = 0x8000;
        big = TRUE;
    }
    if (I32(o, 0x874) > 0) {
        I32(o, 0x874)--;
        return;
    }
    if (!fire || I32(o, 0x878) <= 0)
        return;

    I32(o, 0x93c) = I32(o, 0x938);
    I32(o, 0x940) = I32(o, 0x880) >= 62 ? 62 : I32(o, 0x880);
    I32(o, 0x944) = I32(o, 0x878);
    U8F(o, 0x948) = xoff ? 1 : 0;
    unit = 0;
    setTimer = TRUE;

    switch (I32(o, 0x938)) {
    case 7:
    case 8:
    case 10: {
        s32 n = (I32(o, 0x880) + 15) / 15;
        cnt = I32(o, 0x878);
        if (cnt > n)
            cnt = n;
        if (cnt == 3)
            big = TRUE;
        i = 0;
        if (cnt > 0) {
            tab = kRocketSpreadAngles;
            for (; i < cnt; i++) {
                tgt = 0;
                if (I32(o, 0x834) == 2) {
                    s32 id = U8F(o + i, 0x894);
                    if (id != I32(o, 0xba0))
                        tgt = Race_FindRacerByNetPlayer(gRace, id);
                } else {
                    s32 pos;
                    s32 j;
                    s32 n2;
                    if (xoff)
                        pos = (i + 1) + I32(o, 0xb58);
                    else
                        pos = I32(o, 0xb58) - (i + 1);
                    q = o + i;
                    U8F(q, 0x894) = I32(o, 0xba0);
                    j = 0;
                    n2 = I32(gRace, 0x774);
                    for (; j < n2; j++) {
                        u8 *p = gRacers[j];
                        if (p != o && pos == I32(p, 0xb58)) {
                            tgt = p;
                            U8F(q, 0x894) = I32(p, 0xba0);
                            break;
                        }
                    }
                }
                ProjectilePool_AdvanceProjectile(data_027e0068, ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), xoff + tab.v[i], tgt, big, extra), extraV);
            }
        }
        if (!U8F(o, 0x87c))
            I32(o, 0x878) -= cnt - 1;
        {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            AudioManager_PlayEffect3D(gAudioManager, 0x3fb5167c, &v);
        }
        break;
    }
    case 13:
    case 14:
    case 15:
        if (I32(o, 0x878) == 3 && I32(o, 0x880) >= 30) {
            big = TRUE;
            ProjectilePool_AdvanceProjectile(data_027e0068, ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), 0xa000, unit, TRUE, extra), extraV);
            unit = ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), 0x6000, 0, TRUE, extra);
            ProjectilePool_AdvanceProjectile(data_027e0068, unit, extraV);
            if (!U8F(o, 0x87c))
                I32(o, 0x878) -= 2;
        }
        ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), 0x8000, 0, big, 0);
        ProjectilePool_AdvanceProjectile(data_027e0068, unit, extraV);
        if (I32(o, 0x938) == 15) {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            AudioManager_PlayEffect3D(gAudioManager, 0x61daa348, &v);
        } else {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            AudioManager_PlayEffect3D(gAudioManager, 0xe1b857bb, &v);
        }
        break;
    case 6:
    case 12:
        if (I32(o, 0x878) == 3 && I32(o, 0x880) >= 30) {
            big = TRUE;
            ProjectilePool_AdvanceProjectile(data_027e0068, ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), xoff + 0x800, unit, TRUE, extra), extraV);
            ProjectilePool_AdvanceProjectile(data_027e0068, ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), xoff + 0xf800, unit, TRUE, extra), extraV);
            if (!U8F(o, 0x87c))
                I32(o, 0x878) -= 2;
        }
    case 4:
    case 5:
    case 9:
    case 11:
    case 19:
        ProjectilePool_AdvanceProjectile(data_027e0068, ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), xoff, 0, big, extra), extraV);
        if (I32(o, 0x938) != 4) {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            AudioManager_PlayEffect3D(gAudioManager, 0x3fb5167c, &v);
        } else {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            AudioManager_PlayEffect3D(gAudioManager, 0x4ce7eb0a, &v);
        }
        break;
    case 1:
    case 2:
        Boost_0202999c(o, 0x1000);
        break;
    case 3:
        I32(o, 0x94c) = 420 - extraV;
        if (I32(o, 0x94c) < 0)
            I32(o, 0x94c) = 0;
        if (I32(o, 0x834) == 0)
            STAudio_Play(0x992c03ea, 0, 0);
        break;
    case 18: {
        BOOL skip;
        I32(o, 0x958) = 600;
        AudioUtil_SNPrintf(buf, 0x40, data_0210676c, data_02106140[I32(o, 0x83c)].w[0]);
        Debug_Printf(data_02106774, buf);
        AudioManager_StartRevengeMusic(gAudioManager, Audio_HashString(buf));
        STAudio_Play(0x60c4cf08, 0, 0);
        if (I32(o, 0x834) == 0) {
            skip = FALSE;
            if (*(vu16 *)0x02fffc40 == 2)
                skip = TRUE;
            if (!skip) {
                Announce_0202999c(o);
            }
            { u8 *p = gGameData + 0x174; SaveData_IncrementU32(p, p + 0xe8); }
        }
        RacerAnimator_StartAllStar(PTR(o, 0x764));
        if (PTR(o, 0x76c) != 0)
            ASFXProp_SetState(PTR(o, 0x76c), 0);
        U8F(o, 0x87c) = 1;
        U8F(o, 0x974) = 1;
        I32(o, 0x928) = 0;
        I32(o, 0x9cc) = 0;
        I32(o, 0x950) = 0;
        I32(o, 0x95c) = 0;
        I32(o, 0x960) = 0;
        I32(o, 0x968) = 0;
        I32(o, 0x964) = 0;
        I32(o, 0x954) = 0;
        I32(o, 0x94c) = 0;
        break;
    }
    case 20:
    case 21:
        return;
    case 22:
    case 32:
        if (I32(o, 0x814) != 1 && I32(o, 0x8ac) == 0) {
            I32(o, 0x8ac) = 80;
            Boost_0202999c(o, 0x400);
        } else {
            setTimer = FALSE;
        }
        break;
    case 23:
        if (I32(PTR(o, 0x764), 0x108) == 30)
            break;
        RacerAnimator_PlayAllStarAction(PTR(o, 0x764));
        ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        I32(o, 0x82c) = 0x52f663f9;
        I32(o, 0x824) = 10;
        I32(o, 0x828) = 0;
        break;
    case 24:
        if (I32(o, 0x814) == 1)
            break;
        if (I32(PTR(o, 0x764), 0x108) == 30)
            break;
        Boost_0202999c(o, 0x800);
        RacerAnimator_PlayAllStarAction(PTR(o, 0x764));
        I32(o, 0x82c) = 0x52f663f9;
        I32(o, 0x824) = 30;
        I32(o, 0x828) = 0;
        if (PTR(o, 0x76c) != 0)
            ASFXProp_SetState(PTR(o, 0x76c), 3);
        break;
    case 25: {
        Vec_0202999c v = *(Vec_0202999c *)(o + 4);
        AudioManager_PlayEffect3D(gAudioManager, 0x3fb5167c, &v);
        if (Rand_0202999c((Rnd_0202999c *)(o + 0xa80), 100) < 50) {
            RacerAnimator_PlayAllStarAction(PTR(o, 0x764));
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState(PTR(o, 0x76c), 3);
        } else {
            RacerAnimator_PlayAllStarAction2(PTR(o, 0x764));
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState(PTR(o, 0x76c), 4);
        }
        ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        break;
    }
    case 29:
        if (I32(PTR(o, 0x764), 0x108) == 30)
            break;
        RacerAnimator_PlayAllStarAction(PTR(o, 0x764));
        ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        I32(o, 0x82c) = 0x52f663f9;
        I32(o, 0x824) = 15;
        I32(o, 0x828) = 0;
        if (PTR(o, 0x76c) != 0)
            ASFXProp_SetState(PTR(o, 0x76c), 3);
        break;
    case 26:
        ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        I32(o, 0x82c) = 0x3fb5167c;
        I32(o, 0x824) = 15;
        I32(o, 0x828) = 0;
        break;
    case 27:
        ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        I32(o, 0x82c) = 0x3fb5167c;
        I32(o, 0x824) = 15;
        I32(o, 0x828) = 0;
        break;
    case 28:
        if (I32(PTR(o, 0x764), 0x108) == 30 || I32(PTR(o, 0x764), 0x108) == 31)
            break;
        Boost_0202999c(o, 0x800);
        if (I32(o, 0x840) < data_02105dd0[0x68 / 4]) {
            RacerAnimator_PlayAllStarAction(PTR(o, 0x764));
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState(PTR(o, 0x76c), 3);
        } else {
            RacerAnimator_PlayAllStarAction2(PTR(o, 0x764));
            if (PTR(o, 0x76c) != 0)
                ASFXProp_SetState(PTR(o, 0x76c), 4);
        }
        break;
    case 30:
        if (I32(PTR(o, 0x764), 0x108) == 30)
            break;
        Boost_0202999c(o, 0x800);
        RacerAnimator_PlayAllStarAction(PTR(o, 0x764));
        if (PTR(o, 0x76c) != 0)
            ASFXProp_SetState(PTR(o, 0x76c), 3);
        break;
    case 31: {
        if (I32(o, 0x840) < data_02105dd0[0x58 / 4])
            RacerAnimator_PlayAllStarAction(PTR(o, 0x764));
        else
            RacerAnimator_PlayAllStarAction2(PTR(o, 0x764));
        ProjectilePool_Fire(data_027e0068, o, I32(o, 0x938), 0, 0, 0, 0);
        {
            Vec_0202999c v = *(Vec_0202999c *)(o + 4);
            AudioManager_PlayEffect3D(gAudioManager, 0x3fb5167c, &v);
        }
        break;
    }
    case 0:
        break;
    case 16:
    case 17:
        break;
    }

    if (setTimer)
        I32(o, 0x874) = 30;
    if (I32(o, 0x938) != 3)
        I32(o, 0x94c) = I32(o, 0x94c) > 16 ? 16 : I32(o, 0x94c);
    if (I32(o, 0x938) == 9) {
        I32(o, 0x938) = 0x13;
        return;
    }
    if (!U8F(o, 0x87c)) {
        if (--I32(o, 0x878) == 0)
            I32(o, 0x938) = 0;
    }
}
#pragma thumb reset
