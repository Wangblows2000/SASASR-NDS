// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_0202688c {
    fx32 x, y, z;
    Vec_0202688c() {}
    Vec_0202688c(fx32 a, fx32 b, fx32 c) : x(a), y(b), z(c) {}
    Vec_0202688c(const Vec_0202688c &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_0202688c &operator=(const Vec_0202688c &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct Mtx_0202688c { fx32 m[9]; };
struct Sub174_0202688c {
    u8 pad0[0xf0];
    u8 bf0;
};

struct Tri_0202688c {
    Vec_0202688c pos;
    s16 n1[3];
    s16 n2[3];
    u16 f18;
    u16 f1a_0 : 5;
    u16 f1a_5 : 4;
    u16 f1a_9 : 7;
    s32 f1c;
};

struct TriTbl_0202688c {
    Tri_0202688c *tris;
};

struct Sub764_0202688c {
    u8 pad0[0x114];
    s32 f114;
};

struct Slot_0202688c {
    s32 idx;
    u8 pad4[0x10];
};

struct Racer_0202688c;

struct Racer_0202688c {
    u8 pad0[0x4];
    Vec_0202688c pos;
    Mtx_0202688c mtx;
    u8 pad34[0x624];
    u8 b658;
    u8 pad659[0x3];
    s32 f65c;
    u8 b660;
    u8 b661;
    u8 pad662[0x2];
    s32 f664;
    u8 pad668[0x38];
    s32 f6a0;
    u8 pad6a4[0xc0];
    Sub764_0202688c * f764;
    u8 pad768[0x4c];
    u8 f7b4;
    u8 pad7b5[0x47];
    s32 f7fc;
    s32 f800;
    u8 pad804[0x30];
    s32 f834;
    u8 pad838[0x4];
    s32 f83c;
    u8 pad840[0xc];
    s32 f84c;
    u8 pad850[0xa];
    u8 b85a;
    u8 pad85b[0x41];
    s32 f89c;
    s32 f8a0;
    u8 pad8a4[0x8];
    s32 f8ac;
    u8 pad8b0[0x10];
    u8 b8c0;
    u8 pad8c1[0x3];
    s32 f8c4;
    u8 pad8c8[0x40];
    s32 f908;
    s32 f90c;
    u8 pad910[0xad];
    u8 b9bd;
    u8 pad9be[0x2];
    Racer_0202688c * f9c0;
    s32 f9c4;
    s32 f9c8;
    s32 f9cc;
    u8 pad9d0[0xc];
    Mtx_0202688c f9dc;
    u8 pada00[0xc];
    Mtx_0202688c fa0c;
    Mtx_0202688c fa30;
    u8 pada54[0xc];
    Vec_0202688c fa60;
    u8 pada6c[0xc];
    u8 ba78;
    u8 pada79[0x2f];
    s32 faa8;
    u8 padaac[0x18];
    s32 fac4;
    u8 padac8[0x7];
    u8 bacf;
    u8 padad0[0x14];
    Slot_0202688c slots[5];
    u8 padb48[0x8];
    s32 fb50;
    u8 padb54[0xd];
    u8 bb61;
    u8 bb62;
    u8 padb63[0x75];
    s32 fbd8;
};

struct World_0202688c {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[0x2648];
    TriTbl_0202688c * f2658;
    u8 pad265c[0xc4];
    s32 f2720;
};

struct G_0202688c {
    u8 pad0[0x174];
    Sub174_0202688c f174;
};

struct G114_0202688c {
    u8 pad0[0x34c];
    u8 b34c;
};

struct G6c_0202688c {
    u8 pad0[0x774];
    s32 f774;
};

struct P_02105ed0 {
    s32 f0;
    fx32 f4;
    fx32 f8;
    s32 fc;
};

extern "C" {
extern World_0202688c *gTrack;
extern G_0202688c *gGameData;
extern void *data_027e018c;
extern G6c_0202688c *gRace;
extern G114_0202688c *gRaceResults;
extern u32 kRivals[];
extern u32 data_020ec3f8[];
extern Mtx_0202688c kMtx33Identity;
extern P_02105ed0 data_02105ed0;

s32 Track_GetPrevPathNode(World_0202688c *w, s32 i);
s32 Track_FindNearestPathNode(World_0202688c *w, Vec_0202688c *pos);
s32 Track_GetNextPathNode(World_0202688c *w, s32 i);
void SaveData_UnlockChallenge(void *o, s32 i);
void Racer_PlayAttackVoice(Racer_0202688c *a, Racer_0202688c *b);
BOOL NetManager_GetLinkType(void *p);
void SaveData_IncrementU8(void *a, void *b);
void RacerAnimator_Reset(Sub764_0202688c *p);
void Vehicle_ResetMotion(Racer_0202688c *r);
void RacerCounters_Add(void *p, s32 a, s32 b);
void Racer_SetDriveState(Racer_0202688c *r, s32 a);
void AiController_Reset(s32 a);
void VEC_Normalize(const Vec_0202688c *in, Vec_0202688c *out);
void VEC_CrossProduct(const Vec_0202688c *a, const Vec_0202688c *b, Vec_0202688c *out);
}

static inline fx32 FxMul_0202688c(fx32 a, fx32 b)
{
    return (fx32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

static inline void Set_0202688c(s32 *out, fx32 x, fx32 y, fx32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static inline void Sub_0202688c(s32 *out, const Vec_0202688c &a, const Vec_0202688c &b)
{
    Set_0202688c(out, a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline void Scale_0202688c(s32 *out, const Vec_0202688c &a, fx32 k)
{
    Set_0202688c(out, FxMul_0202688c(a.x, k), FxMul_0202688c(a.y, k), FxMul_0202688c(a.z, k));
}

static inline void FromS16_0202688c(s32 *out, const s16 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static inline void Copy_0202688c(s32 *out, const s32 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
}

static inline Vec_0202688c &Row_0202688c(Mtx_0202688c *m, int i)
{
    return *(Vec_0202688c *)&m->m[i * 3];
}

static inline s32 Abs_0202688c(s32 v, s32 zero)
{
    s32 m;
    s32 n;
    return *((v < zero) ? (n = -v, &n) : (m = v, &m));
}

static inline u32 Find_0202688c(s32 key)
{
    u32 i;
    for (i = 0; i < 20; i++) {
        if (key == kRivals[i * 2])
            return data_020ec3f8[i * 2];
    }
    return 0;
}

static inline void Update_0202688c(Sub174_0202688c *s)
{
    SaveData_IncrementU8(s, &s->bf0);
    if (s->bf0 >= 0x28)
        SaveData_UnlockChallenge(s, 0x15);
}

static inline void Credit_0202688c(Racer_0202688c *r, BOOL flag)
{
    Racer_0202688c *p = r->f9c0;
    if (p == 0 || flag != 0) {
        return;
    }
    if (r->faa8 - r->f9c4 < 0xd2) {
        if (p->f834 == 0) {
            SaveData_UnlockChallenge(&gGameData->f174, 0x23);
        }
        Racer_PlayAttackVoice(p, r);
        if (p->f834 == 0) {
            u32 v = Find_0202688c(p->f83c);
            if (v == (u32)r->f83c) {
                p->f9c8++;
            }
            if (p->f764->f114 == 3) {
                if (++p->f9cc == 3) {
                    SaveData_UnlockChallenge(&gGameData->f174, 0x20);
                }
            }
            if (NetManager_GetLinkType(data_027e018c) && gRaceResults->b34c) {
                Update_0202688c(&gGameData->f174);
            }
        }
    }
    r->f9c0 = 0;
}

#pragma thumb on

extern "C" void Racer_Respawn(Racer_0202688c *r, bool flag)
{
    Vec_0202688c d;
    Vec_0202688c n2;
    Vec_0202688c n1;
    Vec_0202688c tp;
    Vec_0202688c sc1;
    Vec_0202688c sc2;
    Tri_0202688c *a;
    Tri_0202688c *b;
    s32 prev;
    s32 half;
    s32 va;
    s32 vb;
    u8 f;

    if (r->f834 == 2) {
        return;
    }
    if (flag) {
        s32 idx = Track_GetPrevPathNode(gTrack, r->fb50);
        r->pos = gTrack->f2658->tris[idx].pos;
    } else {
        s32 i;
        s32 min;
        s32 best;

        best = -1;
        min = 0x7fffffff;
        for (i = 0; i < 5; i++) {
            s32 v = gTrack->f2658->tris[r->slots[i].idx].f1c;
            if (v < min) {
                best = i;
                min = v;
            }
        }
        s32 idx = Track_GetPrevPathNode(gTrack, r->slots[best].idx);
        Copy_0202688c((s32 *)&tp, (s32 *)&gTrack->f2658->tris[idx].pos);
        r->pos = tp;
    }
    r->b658 = 1;
    r->f65c = 0;
    r->b660 = 0;
    r->b661 = 0;
    r->b9bd = 1;
    r->f7fc = 0;
    r->f800 = 0;
    Credit_0202688c(r, flag);
    RacerAnimator_Reset(r->f764);
    r->f908 = 0;
    r->f90c = 0;
    r->f84c = 0;
    r->f664 = 0;
    r->ba78 = 0;
    r->b85a = 0;
    r->b8c0 = 0;
    r->f8ac = 0;
    prev = r->fb50;
    r->fb50 = Track_FindNearestPathNode(gTrack, &r->pos);
    if (r->bacf == 0) {
        va = gTrack->f2658->tris[prev].f1c;
        vb = gTrack->f2658->tris[r->fb50].f1c;
        half = gTrack->f2720 / 2;
        if (Abs_0202688c(va - vb, data_02105ed0.fc) > half) {
            if (vb > va) {
                r->fac4 = -1;
            } else {
                r->fac4 = 1;
            }
        }
    }
    s32 idx = Track_GetNextPathNode(gTrack, r->fb50);
    Tri_0202688c *tris = gTrack->f2658->tris;
    a = &tris[r->fb50];
    b = &tris[idx];
    Sub_0202688c((s32 *)&d, b->pos, a->pos);
    const s16 *p2 = a->n2;
    FromS16_0202688c((s32 *)&n2, p2);
    const s16 *p1 = a->n1;
    FromS16_0202688c((s32 *)&n1, p1);
    *(Vec_0202688c *)&r->mtx.m[0] = n2;
    *(Vec_0202688c *)&r->mtx.m[3] = n1;
    *(Vec_0202688c *)&r->mtx.m[6] = d;
    Vec_0202688c u2;
    Vec_0202688c u1;
    Vec_0202688c t2;
    Vec_0202688c t1;
    u1 = Row_0202688c(&r->mtx, 1);
    VEC_Normalize(&u1, &u1);
    t1 = u1;
    u2 = Row_0202688c(&r->mtx, 2);
    VEC_Normalize(&u2, &u2);
    t2 = u2;
    VEC_CrossProduct(&t1, &t2, &Row_0202688c(&r->mtx, 0));
    VEC_Normalize(&Row_0202688c(&r->mtx, 0), &Row_0202688c(&r->mtx, 0));
    VEC_CrossProduct(&Row_0202688c(&r->mtx, 0), &t1, &Row_0202688c(&r->mtx, 2));
    VEC_Normalize(&Row_0202688c(&r->mtx, 2), &Row_0202688c(&r->mtx, 2));
    *(Vec_0202688c *)&r->mtx.m[3] = t1;
    r->fa0c = r->mtx;
    r->f9dc = r->fa0c;
    r->fa30 = kMtx33Identity;
    Vehicle_ResetMotion(r);
    Scale_0202688c((s32 *)&sc1, Row_0202688c(&r->mtx, 2), data_02105ed0.f8);
    r->fa60 = sc1;
    r->f8c4 = 0x4000;
    if (!flag) {
        RacerCounters_Add(&r->f7b4, 5, 1);
    }
    Racer_SetDriveState(r, 0);
    f = 0;
    if (gTrack->f2658->tris[r->fb50].f1a_5 & 4) {
        f = 1;
    }
    r->bb61 = f;
    if (r->bb61 != 0) {
        r->bb62 = 0;
    }
    if (r->f834 == 1) {
        AiController_Reset(r->f6a0);
        Scale_0202688c((s32 *)&sc2, Row_0202688c(&r->mtx, 2), data_02105ed0.f4);
        r->fa60 = sc2;
        r->f8c4 = 0x2000;
    }
    s32 v;
    if (NetManager_GetLinkType(data_027e018c) == 3) {
        v = gRace->f774 * 5;
    } else {
        v = gRace->f774 * 2;
    }
    r->fbd8 = v + 8;
    if (r->f834 != 1) {
        r->f89c = 0xb4;
        r->f8a0 = 0;
    }
}

#pragma thumb reset
