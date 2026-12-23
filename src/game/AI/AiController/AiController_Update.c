#include <nitro/types.h>
#include "w13/rand.h"

typedef struct { fx32 x, y, z; } Vec_02019818;
typedef struct { fx32 m[3][3]; } Mtx_02019818;

typedef struct {
    Vec_02019818 pos;
    u8 padc[0x12 - 0xc];
    s16 n[3];
    u8 pad18[0x1a - 0x18];
    u16 f1a_lo : 5;
    u16 side : 4;
    u16 f1a_hi : 7;
    u8 pad1c[0x20 - 0x1c];
} Tri_02019818;

typedef struct {
    Tri_02019818 *tris;
} TriTbl_02019818;

typedef struct {
    u8 pad0[0x2658];
    TriTbl_02019818 *f2658;
    u8 pad265c[0x2720 - 0x265c];
    s32 f2720;
} World_02019818;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
    u8 pad778[0x77c - 0x778];
    s32 f77c;
} Game_02019818;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[0x28 - 0x20];
} Ent_02019818;

typedef struct {
    s32 f0;
    u8 pad4[0xc - 4];
    Ent_02019818 *fc;
} Sel_02019818;

typedef struct {
    u8 pad0[4];
    Vec_02019818 pos;
} Obj_02019818;

typedef struct {
    u8 pad0[4];
    Vec_02019818 pos;
    Mtx_02019818 m10;
    u8 pad34[0xd8 - 0x34];
    Mtx_02019818 m;
    u8 padfc[0x120 - 0xfc];
    u8 f120;
    u8 pad121[0x12c - 0x121];
    Vec_02019818 f12c;
    u8 pad138[0x69c - 0x138];
    s32 f69c;
    u8 pad6a0[0x724 - 0x6a0];
    s32 f724;
    u8 pad728[0x814 - 0x728];
    s32 f814;
    u8 pad818[0x85a - 0x818];
    u8 f85a;
    u8 pad85b[0x85c - 0x85b];
    s32 f85c;
    u8 pad860[0x8c4 - 0x860];
    s32 f8c4;
    u8 pad8c8[0x908 - 0x8c8];
    s32 f908;
    u8 pad90c[0x938 - 0x90c];
    s32 f938;
    u8 pad93c[0x954 - 0x93c];
    s32 f954;
    s32 f958;
    u8 pad95c[0x964 - 0x95c];
    s32 f964;
    u8 pad968[0x9b4 - 0x968];
    s32 f9b4;
    u8 pad9b8[0xa78 - 0x9b8];
    u8 fa78;
    u8 pada79[0xa80 - 0xa79];
    UnkRand_w13 rng;
    u8 pada98[0xacc - 0xa98];
    u8 facc;
    u8 padacd;
    u8 face;
    u8 padacf;
    s32 fad0;
    Vec_02019818 fad4;
    u8 padae0[0xb50 - 0xae0];
    s32 fb50;
    u8 padb54[0xb58 - 0xb54];
    s32 fb58;
    s32 fb5c;
    u8 padb60;
    u8 fb61;
} Racer_02019818;

typedef struct {
    u8 pad0[4];
    Racer_02019818 *racer;
    u8 pad8[0x44 - 8];
    s32 f44;
    s32 f48;
    u8 f4c;
    u8 pad4d[0x50 - 0x4d];
    s32 f50;
    Vec_02019818 f54;
    Obj_02019818 *f60;
    s32 f64;
    fx32 f68;
    fx32 f6c;
    u32 f70;
    u8 f74;
    u8 pad75[0x78 - 0x75];
    s32 f78;
    s32 f7c;
    u32 f80;
    u8 pad84[0x88 - 0x84];
    s32 f88;
    u8 pad8c[0x90 - 0x8c];
    u8 f90;
    u8 pad91[0x94 - 0x91];
    s32 f94;
    u8 f98;
    u8 pad99[0x9c - 0x99];
    s32 f9c;
    s32 fa0;
    s32 fa4;
    s32 fa8;
    s32 fac;
    s32 fb0;
} Ai_02019818;

typedef struct {
    s32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c;
} Prm_02019818;

typedef struct {
    s32 f0, f4;
    s32 f8[2];
    s32 f10, f14, f18;
    u32 f1c;
} Diff_02019818;

extern Prm_02019818 kAiTuning;
extern Diff_02019818 sAiDifficultyParams[];
extern Racer_02019818 *gRacers[];
extern Game_02019818 *gRace;
extern World_02019818 *gTrack;
extern Sel_02019818 *gTrackTable;

#ifdef __cplusplus
extern "C" {
#endif
void Racer_ApplyInputs(Racer_02019818 *r, fx32 *s, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10);
void AiController_SetRole(Ai_02019818 *p, s32 mode);
fx32 VEC_Distance(const Vec_02019818 *a, const Vec_02019818 *b);
s32 Racer_GetPathDistance(Racer_02019818 *r);
s32 Racer_GetCompletedLaps(Racer_02019818 *r);
fx32 FX_Mul(fx32 a, fx32 b);
s32 Track_FindNearestPathNode(World_02019818 *w, Vec_02019818 *pos);
fx32 FX_Div(fx32 a, fx32 b);
s32 AiController_AdvancePathNode(Ai_02019818 *p, s32 a, s32 b);
BOOL Racer_IsAheadOnTrack(Racer_02019818 *a, Racer_02019818 *b);
void AiController_FindTarget(Ai_02019818 *p, s32 mode, s32 id);
void MTX_Inverse33(const Mtx_02019818 *src, Mtx_02019818 *dst);
void MTX_MultVec33(const Vec_02019818 *v, const Mtx_02019818 *m, Vec_02019818 *out);
fx32 FX_Atan2(fx32 y, fx32 x);
s32 Track_GetPrevPathNode(World_02019818 *w, s32 i);
fx32 VEC_DotProduct(const Vec_02019818 *a, const Vec_02019818 *b);
u16 FX_AcosIdx(fx32 x);
u8 AiController_ShouldUsePickup(Ai_02019818 *p);
void AiController_ResetPickupDelay(Ai_02019818 *p);
fx32 VEC_Mag(const Vec_02019818 *v);
void Racer_ResetPathNode(Racer_02019818 *r);

void AiController_Update(Ai_02019818 *p);
#ifdef __cplusplus
}
#endif
#define MAX_02019818(a, b) ((a) >= (b) ? (a) : (b))
#define FXMUL_02019818(a, b) ((fx32)(((u64)(s64)(a) * (u64)(s64)(b) + 0x800ULL) >> 12))

#pragma optimization_level 3
#pragma thumb on
static inline fx32 Abs_02019818(fx32 a) { return a < 0 ? -a : a; }

static inline fx32 AbsDiff_02019818(fx32 a, fx32 b) { b = a - b; return b < 0 ? -b : b; }
static inline u32 Rand_02019818(Racer_02019818 *c, u32 max)
{
    c->rng.x = c->rng.mul * c->rng.x + c->rng.add;
    if (max == 0) {
        return (u32)(c->rng.x >> 32);
    }
    return (u32)(((c->rng.x >> 32) * max) >> 32);
}

static inline s32 Side_02019818(World_02019818 *w, s32 i)
{
    if (w->f2658->tris[i].side & 1) return 1;
    if (w->f2658->tris[i].side & 2) return 2;
    return 0;
}
static inline BOOL AbsGt_02019818(fx32 a, const s32 *l)
{
    return Abs_02019818(a) > *l;
}

static inline BOOL AbsLt_02019818(fx32 a, const s32 *l)
{
    return Abs_02019818(a) < *l;
}

static inline void SetV_02019818(s32 *v, fx32 x, fx32 y, fx32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Out_02019818(Ai_02019818 *p, fx32 steer, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10)
{
    fx32 s = steer;
    Racer_ApplyInputs(p->racer, &s, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

void AiController_Update(Ai_02019818 *p)
{
    Vec_02019818 tgt;
    Mtx_02019818 m;
    Vec_02019818 fwd;
    Vec_02019818 off;
    Vec_02019818 off2;
    Vec_02019818 nv;
    Vec_02019818 dv;
    s32 behind;
    Racer_02019818 *best;
    u8 f4c, f48, f44, f40, f3c;
    s32 old;
    s32 mode;
    fx32 scale;
    fx32 steer;
    fx32 bd;
    u8 f24, f20;
    s32 dist;
    fx32 ang;
    s32 i;

    if (p->racer->face != 0 && p->f98 == 0) {
        Out_02019818(p, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    if (p->f90 != 0) {
        p->f90 = 0;
        if ((u32)(p->racer->f69c - 1) <= 1) {
            AiController_SetRole(p, 2);
        }
        if (p->racer->f69c == 3) {
            AiController_SetRole(p, 0);
        }
    }
    behind = 0;
    if (gRacers[0]->fb58 > p->racer->fb58) {
        behind = 1;
    }
    if (gRace->f77c == 1) {
        s32 a = 0;
        if (p->racer->f9b4 < kAiTuning.f4c && behind) {
            a = p->f74;
        }
        Out_02019818(p, 0, a, 0, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    if (++p->f64 < 5) {
        return;
    }
    p->f64 = 0;
    if (VEC_Distance(&p->f54, &p->racer->pos) < 0x19a && p->racer->f814 != 3) {
        p->f50++;
    } else {
        p->f50 = 0;
    }
    if (p->racer->facc != 0) {
        p->f70 = 2;
        p->f68 = 0x800;
    }
    p->f54.x = p->racer->pos.x;
    p->f54.y = p->racer->pos.y;
    p->f54.z = p->racer->pos.z;
    scale = 0x1000;
    if (p->f70 & 0x70) {
        s32 base;
        s32 d;
        s32 w;
        u32 fl;
        best = gRacers[0];
        if (!(p->f70 & 0x40)) {
            s32 rank = p->racer->fb58;
            s32 j;
            s32 n;
            if (behind) {
                if (rank < 6) {
                    rank++;
                }
            } else if (rank > 1) {
                rank--;
            }
            n = gRace->f774;
            for (j = 0; j < n; j++) {
                Racer_02019818 *o = gRacers[j];
                if (rank == o->fb58) {
                    best = o;
                    break;
                }
            }
        }
        base = Racer_GetPathDistance(best);
        if (p->f70 & 0x40) {
            base += 0x898000;
        }
        d = Racer_GetCompletedLaps(p->racer) - Racer_GetCompletedLaps(best);
        w = gTrack->f2720;

        { s32 q = Racer_GetPathDistance(p->racer); dist = (q + d * w - base) >> 19; }

        fl = p->f70;
        if ((fl & 0x20) && dist > p->f9c) {
            dist -= p->f9c;
            if (dist > p->fa0) {
                dist = p->fa0;
            }
            scale = 0x1000 - (dist << 12) / p->fa4;
        }
        if (fl & 0x10) {
            if (dist < -p->fa8) {
                dist += p->fa8;
                if (dist < -p->fac) {
                    dist = -p->fac;
                }
                scale = 0x1000 - (dist << 12) / p->fb0;
            }
            if (dist < 0 && kAiTuning.f48 == scale) {
                scale = 0xf9a;
            }
        }
    }
    p->f6c = FX_Mul(p->f68, scale);
    steer = 0;
    f20 = 0;
    f24 = 0;
    f4c = 0;
    f48 = 0;
    f44 = 0;
    f40 = 0;
    f3c = 0;
    if (p->f48 != 0) {
        f24 = p->f4c;
        if (f24 == 0) {
            f20 = 1;
        }
        p->f48--;
    } else {
        Diff_02019818 *e;
        s32 near;
        if (p->f44 == steer - 1) {
            p->f44 = Track_FindNearestPathNode(gTrack, &p->racer->pos);
        }
        {
            Vec_02019818 *v = &gTrack->f2658->tris[p->f44].pos;
            tgt.x = v->x;
            tgt.y = v->y;
            tgt.z = v->z;
            old = p->f44;
        }
        if (p->f60 == 0) {
            if (p->racer->fa78 == 0) {
                s32 lvl = FX_Div(p->racer->f8c4, kAiTuning.f44) >> 12;
                u32 fl;
                if (lvl < 1) {
                    lvl = 1;
                }
                if (lvl > 5) {
                    lvl = 5;
                }
                p->f44 = AiController_AdvancePathNode(p, p->racer->fb50, lvl);
                fl = p->f70;
                if (fl & 4) {
                    mode = 0;
                } else if (fl & 8) {
                    mode = 2;
                } else {
                    mode = 1;
                }
                if ((p->f70 & 1)) {
                    if (p->racer->f8c4 > kAiTuning.f40) {
                        World_02019818 *w = gTrack;
                        switch (Side_02019818(w, p->f44)) {
                        case 1:
                            mode = 0;
                            break;
                        case 2:
                            mode = 2;
                            break;
                        }
                    }
                }
                if (fl & 2) {
                    if (p->racer->f958 <= 0) {
                        bd = 0xfa000;
                        for (i = 0; i < gRace->f774; i++) {
                            Racer_02019818 *o = gRacers[i];
                            Racer_02019818 *me = p->racer;
                            fx32 dx, dy, dz, dd;
                            if (o == me) {
                                continue;
                            }

                            dx = AbsDiff_02019818(me->pos.x, o->pos.x);
                            dy = AbsDiff_02019818(me->pos.y, o->pos.y);
                            dz = AbsDiff_02019818(me->pos.z, o->pos.z);
                            dd = MAX_02019818(dx, MAX_02019818(dy, dz));

                            if (dd < bd && !Racer_IsAheadOnTrack(me, o)) {
                                bd = dd;
                                if (o->fb5c > kAiTuning.f3c) {
                                    mode = 0;
                                } else if (o->fb5c < kAiTuning.f38) {
                                    mode = 2;
                                } else if (p->racer->fb5c > kAiTuning.f34) {
                                    mode = 2;
                                } else {
                                    mode = 0;
                                }
                            }
                        }
                    }
                }
                {
                    Vec_02019818 *v = &gTrack->f2658->tris[p->f44].pos;
                    tgt.x = v->x;
                    tgt.y = v->y;
                    tgt.z = v->z;
                }
                switch (mode) {
                case 0: {
                    Tri_02019818 *t = &gTrack->f2658->tris[p->f44];
                    s16 *n = t->n;
                    fx32 k = kAiTuning.f30;
                    SetV_02019818((s32 *)&off, FXMUL_02019818(n[0], k), FXMUL_02019818(n[1], k), FXMUL_02019818(n[2], k));
                    tgt.x -= off.x;
                    tgt.y -= off.y;
                    tgt.z -= off.z;
                    break;
                }
                case 2: {
                    Tri_02019818 *t = &gTrack->f2658->tris[p->f44];
                    s16 *n = t->n;
                    fx32 k = kAiTuning.f2c;
                    SetV_02019818((s32 *)&off2, FXMUL_02019818(n[0], k), FXMUL_02019818(n[1], k), FXMUL_02019818(n[2], k));
                    tgt.x += off2.x;
                    tgt.y += off2.y;
                    tgt.z += off2.z;
                    break;
                }
                }
            }
            if (old != p->f44 && p->f44 == 0) {
                p->f80 = Rand_02019818(p->racer, 0xffffffff);
            }
            if (p->racer->f938 == 0) {
                AiController_FindTarget(p, 1, old);
            }
            if (p->f60 == 0) {
                AiController_FindTarget(p, 0, old);
            }
        } else {
            tgt.x = p->f60->pos.x;
            tgt.y = p->f60->pos.y;
            tgt.z = p->f60->pos.z;
        }
        tgt.x -= p->racer->pos.x;
        tgt.y -= p->racer->pos.y;
        tgt.z -= p->racer->pos.z;
        MTX_Inverse33(&p->racer->m, &m);
        MTX_MultVec33(&tgt, &m, &tgt);
        ang = FX_Atan2(tgt.x, tgt.z);
        if (ang > kAiTuning.f28) {
            ang -= 0x6488;
        }

        if (AbsLt_02019818(ang, &(*(Diff_02019818 *)((u32)&sAiDifficultyParams[p->f88])).f0)) {
            if (AbsLt_02019818(ang, &(*(Diff_02019818 *)((u32)&sAiDifficultyParams[p->f88])).f4) || p->racer->f8c4 < kAiTuning.f0) {
                f24 = 1;
            } else if (AbsGt_02019818(ang, (*(Diff_02019818 *)((u32)&sAiDifficultyParams[p->f88])).f8)) {
                f20 = 1;
            }
            e = &sAiDifficultyParams[p->f88];
            steer = FX_Mul(-ang, e->f10);
            {
                s32 ok = 1;
                if (*(volatile s32 *)&gTrackTable->fc[gTrackTable->f0].f18 == 2 &&
                    *(volatile s32 *)&gTrackTable->fc[gTrackTable->f0].f1c == 2) {
                    ok = 0;
                }
                if (*(volatile s32 *)&gTrackTable->fc[gTrackTable->f0].f18 == 5 &&
                    *(volatile s32 *)&gTrackTable->fc[gTrackTable->f0].f1c == 2) {
                    ok = 0;
                }
                if (ok) {
                    s32 k = p->f44;
                    Racer_02019818 *r;
                    near = 0;
                    for (i = 0; i < 2; i++) {
                        near = ((Side_02019818(gTrack, k) != 0) | near) != 0;
                        k = Track_GetPrevPathNode(gTrack, k);
                    }
                    if (AbsGt_02019818(ang, &(*(Diff_02019818 *)((u32)&sAiDifficultyParams[p->f88])).f8[1]) && near) {
                        f4c = 1;
                        if ((p->f70 & 0x80) && p->racer->f85a == 0) {
                            steer = FX_Mul(steer, 0xa000);
                        }
                    }
                    r = p->racer;
                    if (r->f85a != 0 && near) {
                        f4c = 1;
                    }
                    if (r->f85a != 0 && r->fb61 != 0) {
                        f4c = 1;
                    }
                    if (p->f88 == 2 && r->f85a != 0 && r->f85c >= r->f724) {
                        if (Rand_02019818(r, 100) < 0x14) {
                            f4c = 0;
                        }
                    }
                }
            }
        } else {
            f20 = 1;
            if (tgt.x > 0) {
                steer = -0x1000;
            } else {
                steer = f20 << 12;
            }
        }
        if (p->f60 != 0) {
            if (p->racer->f85a != 0) {
                p->f60 = 0;
            } else {
                if (ang < 0) {
                    ang = -ang;
                }
                if (ang > kAiTuning.f20) {
                    p->f60 = 0;
                } else {
                    Racer_02019818 *r = p->racer;
                    fx32 dx, dy, dz, dd;

                    dx = AbsDiff_02019818(p->racer->pos.x, p->f60->pos.x);
                    dy = AbsDiff_02019818(p->racer->pos.y, p->f60->pos.y);
                    dz = AbsDiff_02019818(p->racer->pos.z, p->f60->pos.z);
                    dd = MAX_02019818(dx, MAX_02019818(dy, dz));
                    if (dd < 0x50000) {
                        p->f60 = 0;
                    }
                }
            }
        }
        if (p->racer->fa78 != 0) {
            steer = -steer;
        }
        {
            s32 hit = 0;
            Mtx_02019818 *mm = &p->racer->m;
            Vec_02019818 *v = (Vec_02019818 *)mm->m[2];
            fwd.x = v->x;
            fwd.y = v->y;
            fwd.z = v->z;
            if (VEC_DotProduct(&p->racer->f12c, &fwd) < kAiTuning.f1c) {
                hit = 1;
            }
            if (hit) {
                f3c = 1;
                if (p->f48 > 0) {
                    p->f48 = 0;
                } else {
                    p->f48 = 0xc;
                    p->f4c = f24 == 0 ? f3c : 0;
                }
            }
        }
        if (p->f50 >= 10) {
            p->f48 = 0x18;
            p->f4c = f24 == 0 ? 1 : 0;
            p->f44 = -1;
        }
    }
    if (p->racer->f85a != 0) {
        Racer_02019818 *r = p->racer;
        s32 idx;
        fx32 d;
        fx32 a;
        Tri_02019818 *t;
        f24 = 1;
        idx = r->fb50;
        t = &gTrack->f2658->tris[idx];
        {
            s16 *n = t->n;
            nv.x = n[0];
            nv.y = n[1];
            nv.z = n[2];
        }
        {
            Mtx_02019818 *mm = &r->m10;
            d = VEC_DotProduct(&nv, (Vec_02019818 *)mm->m[2]);
        }
        if (d < kAiTuning.f18) {
            d = -0x1000;
        } else if (d > kAiTuning.f14) {
            d = 0x1000;
        }
        a = (fx32)(((u64)FX_AcosIdx(d) * 0x6487fULL + 0x80000ULL) >> 20) - 0x1922;
        d = FX_Div(p->racer->fb5c, kAiTuning.f10);
        if (d > kAiTuning.f24) {
            d = 0xc00;
        }
        if (d < kAiTuning.f8) {
            d = -0xc00;
        }
        if (Side_02019818(gTrack, idx) == 1) {
            d += 0xc91;
        } else {
            d -= 0xc91;
        }
        steer = -(d - a);
    }
    if (p->f7c > 0) {
        p->f78 = 0;
    }
    if (p->f78 > 0) {
        p->f78--;
    }
    if (p->f78 == 0) {
        f40 = AiController_ShouldUsePickup(p);
    }
    if (f40 != 0) {
        AiController_ResetPickupDelay(p);
    }
    if (p->f94 > 0) {
        p->f94--;
        f48 = 1;
    }
    if (p->racer->f954 > 0 || p->racer->f964 > 0) {
        if (Rand_02019818(p->racer, 100) < 0x19) {
            steer = -steer;
        }
    }
    if (p->racer->f120 == 0 && p->racer->fad0 != 0) {
        Racer_02019818 *r = p->racer;
        if (Rand_02019818(r, 100) < (*(Diff_02019818 *)((u32)&sAiDifficultyParams[p->f88])).f1c) {
            r = p->racer;
            SetV_02019818((s32 *)&dv, r->pos.x - r->fad4.x, r->pos.y - r->fad4.y, r->pos.z - r->fad4.z);
            if (VEC_Mag(&dv) > kAiTuning.f4) {
                f44 = 1;
            }
        }
    }
    if (p->racer->facc != 0) {
        f4c = 0;
        f40 = 0;
        f44 = 0;
    }
    if (p->racer->f908 != 0) {
        steer = 0;
        f24 = 0;
        f20 = 0;
        f4c = 0;
        f40 = 0;
        f44 = 0;
    }

    Out_02019818(p, steer, f24, (f20 | f4c) != 0, f4c, 0, f48, 0, f44, f40, 0);
    if (f3c != 0) {
        Racer_ResetPathNode(p->racer);
    }
}
#pragma thumb reset
