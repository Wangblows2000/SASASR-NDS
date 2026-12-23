#include <nitro/types.h>
#include "game/Racer/RacerAnimator.h"
#include "engine/Model/AnimPlayer.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelAnim.h"
#include "game/Camera/Camera.h"
#include "game/Items/Pickup.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UnkEnt_0202fbc0 UnkEnt_0202fbc0;
typedef struct UnkEnt_0202fc24 UnkEnt_0202fc24;
typedef struct UnkGlob_0202f828 UnkGlob_0202f828;
typedef struct UnkGlob_0202fc24 UnkGlob_0202fc24;
typedef struct UnkInfo_0202f828 UnkInfo_0202f828;
typedef struct UnkPl_0202f828 UnkPl_0202f828;
typedef struct UnkTrk_0202f828 UnkTrk_0202f828;

struct UnkInfo_0202f828 { u8 pad0[4]; s32 f4; };

struct UnkTrk_0202f828 { u8 pad0[0xc]; UnkInfo_0202f828 *fc; };

struct UnkPl_0202f828 {
    u8 pad0[8];
    UnkTrk_0202f828 *f8;
    u8 padc[0x14 - 0xc];
    fx32 f14;
    u8 pad18[0x38 - 0x18];
    void *f38;
    u8 pad3c[0x64 - 0x3c];
    u8 f64;
};

struct UnkGlob_0202f828 { s32 f0; fx32 f4; };

struct UnkEnt_0202fbc0 {
    s32 f0;
    ModelAnim *f4;
};

struct UnkEnt_0202fc24 {
    s32 f0;
    void *f4;
};

struct UnkGlob_0202fc24 {
    u8 f0;
};

#pragma thumb on
static inline Model *res_0202ee30(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202ee30(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[2].anim != NULL && o->priority <= 5) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202ee30(o->racer)->animPlayer, (s32)o->anims[2].anim, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 5;
        o->current = 2;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlaySpinLeft(RacerAnimator *o)
{
    if (o->allStarState == 0) {
        if (start_0202ee30(o) && o->isEnabled != 0 && o->anims[14].anim != NULL) {
            AnimPlayer_SetDefault(res_0202ee30(o->racer)->animPlayer, (u32)o->anims[14].anim, 0x1000, 0);
            o->base = 0xe;
        }
    }
}

static inline Model *res_0202eee0(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202eee0(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[3].anim != NULL && o->priority <= 5) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202eee0(o->racer)->animPlayer, (s32)o->anims[3].anim, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 5;
        o->current = 3;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlaySpinRight(RacerAnimator *o)
{
    if (o->allStarState == 0) {
        if (start_0202eee0(o) && o->isEnabled != 0 && o->anims[14].anim != NULL) {
            AnimPlayer_SetDefault(res_0202eee0(o->racer)->animPlayer, (u32)o->anims[14].anim, 0x1000, 0);
            o->base = 0xe;
        }
    }
}

static inline Model *res_0202ef90(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202ef90(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[1].anim != NULL && o->priority <= 5) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202ef90(o->racer)->animPlayer, (s32)o->anims[1].anim, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 5;
        o->current = 1;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayFlipOut(RacerAnimator *o)
{
    if (o->allStarState == 0) {
        start_0202ef90(o);
    }
}

static inline Model *res_0202effc(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202effc(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[0].anim != NULL && o->priority <= 2) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202effc(o->racer)->animPlayer, (s32)o->anims[0].anim, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 2;
        o->current = 0x0;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayBoost(RacerAnimator *o)
{
    if (o->allStarState == 0) {
        if (start_0202effc(o) && o->isEnabled != 0 && o->anims[14].anim != NULL) {
            AnimPlayer_SetDefault(res_0202effc(o->racer)->animPlayer, (u32)o->anims[14].anim, 0x1000, 0);
            o->base = 0xe;
        }
    }
}
#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

#pragma thumb on

static inline void Play_0202f0ac(RacerAnimator *o, void *h) {
    Racer *p = o->racer;
    Model *q = p->isAllStarModelShown ? p->allStarModel : p->base.model;
    AnimPlayer_Play((Obj_02004b18 *)q->animPlayer, (s32)h, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
}

void RacerAnimator_PlayPositiveReaction(RacerAnimator *o) {
    if (o->isDancing != 0 || o->allStarState != 0) return;
    switch (Rand32_w13(&gRandom, 3)) {
    case 0:
        if (o->isEnabled != 0 && o->anims[7].anim != 0 && o->priority <= 1) {
            Play_0202f0ac(o, o->anims[7].anim);
            o->priority = 1;
            o->current = 7;
            return;
        }
        break;
    case 1:
        if (o->isEnabled != 0 && o->anims[8].anim != 0 && o->priority <= 1) {
            Play_0202f0ac(o, o->anims[8].anim);
            o->priority = 1;
            o->current = 8;
            return;
        }
        break;
    case 2:
        if (o->isEnabled != 0 && o->anims[9].anim != 0 && o->priority <= 1) {
            Play_0202f0ac(o, o->anims[9].anim);
            o->priority = 1;
            o->current = 9;
            return;
        }
        break;
    }
}
#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#pragma thumb on

static inline void Play_0202f218(RacerAnimator *o, void *h) {
    Racer *p = o->racer;
    Model *q = p->isAllStarModelShown ? p->allStarModel : p->base.model;
    AnimPlayer_Play((Obj_02004b18 *)q->animPlayer, (s32)h, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
}

void RacerAnimator_PlayNegativeReaction(RacerAnimator *o) {
    if (o->isDancing != 0 || o->allStarState != 0) return;
    switch (Rand32_w13(&gRandom, 3)) {
    case 0:
        if (o->isEnabled != 0 && o->anims[4].anim != 0 && o->priority <= 1) {
            Play_0202f218(o, o->anims[4].anim);
            o->priority = 1;
            o->current = 4;
            return;
        }
        break;
    case 1:
        if (o->isEnabled != 0 && o->anims[5].anim != 0 && o->priority <= 1) {
            Play_0202f218(o, o->anims[5].anim);
            o->priority = 1;
            o->current = 5;
            return;
        }
        break;
    case 2:
        if (o->isEnabled != 0 && o->anims[6].anim != 0 && o->priority <= 1) {
            Play_0202f218(o, o->anims[6].anim);
            o->priority = 1;
            o->current = 6;
            return;
        }
        break;
    }
}
#pragma thumb reset

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#pragma thumb on

static inline void Play_0202f380(RacerAnimator *o, void *h) {
    Racer *p = o->racer;
    Model *q = p->isAllStarModelShown ? p->allStarModel : p->base.model;
    AnimPlayer_Play((Obj_02004b18 *)q->animPlayer, (s32)h, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
}

void RacerAnimator_PlayTaunt(RacerAnimator *o) {
    if (o->isDancing != 0) return;
    if (o->allStarState == 3) {
        if (o->isEnabled != 0 && o->anims[26].anim != 0 && o->priority <= 7) {
            Play_0202f380(o, o->anims[26].anim);
            o->priority = 7;
            o->current = 0x1a;
            return;
        }
        return;
    } else {
        if (o->allStarState != 0) return;
        switch (Rand32_w13(&gRandom, 3)) {
        case 0:
            if (o->isEnabled != 0 && o->anims[10].anim != 0 && o->priority <= 1) {
                Play_0202f380(o, o->anims[10].anim);
                o->priority = 1;
                o->current = 10;
                return;
            }
            break;
        case 1:
            if (o->isEnabled != 0 && o->anims[11].anim != 0 && o->priority <= 1) {
                Play_0202f380(o, o->anims[11].anim);
                o->priority = 1;
                o->current = 11;
                return;
            }
            break;
        case 2:
            if (o->isEnabled != 0 && o->anims[12].anim != 0 && o->priority <= 1) {
                Play_0202f380(o, o->anims[12].anim);
                o->priority = 1;
                o->current = 12;
                return;
            }
            break;
        }
    }
}

static inline Model *res_0202f554(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202f554(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[13].anim != NULL && o->priority <= 4) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202f554(o->racer)->animPlayer, (s32)o->anims[13].anim, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 4;
        o->current = 0xd;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayGo(RacerAnimator *o)
{
    if (o->allStarState == 0 && o->isDancing == 0) {
        if (start_0202f554(o) && o->isEnabled != 0 && o->anims[14].anim != NULL) {
            AnimPlayer_SetDefault(res_0202f554(o->racer)->animPlayer, (u32)o->anims[14].anim, 0x1000, 0);
            o->base = 0xe;
        }
    }
}

static inline Model *res_0202f60c(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202f60c(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[17].anim != NULL && o->priority <= 3) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202f60c(o->racer)->animPlayer, (s32)o->anims[17].anim, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 3;
        o->current = 0x11;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayJumpTakeOff(RacerAnimator *o)
{
    if (o->allStarState == 0) {
        if (start_0202f60c(o) && o->isEnabled != 0 && o->anims[20].anim != NULL) {
            AnimPlayer_SetDefault(res_0202f60c(o->racer)->animPlayer, (u32)o->anims[20].anim, 0x1000, 0);
            o->base = 0x14;
        }
    }
}

static inline Model *res_0202f6c4(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202f6c4(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[18].anim != NULL && o->priority <= 3) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202f6c4(o->racer)->animPlayer, (s32)o->anims[18].anim, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 3;
        o->current = 0x12;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayJumpLand(RacerAnimator *o)
{
    if (o->allStarState == 0) {
        if (start_0202f6c4(o) && o->isEnabled != 0 && o->anims[14].anim != NULL) {
            AnimPlayer_SetDefault(res_0202f6c4(o->racer)->animPlayer, (u32)o->anims[14].anim, 0x1000, 0);
            o->base = 0xe;
        }
    }
}

static inline Model *res_0202f778(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202f778(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[19].anim != NULL && o->priority <= 3) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202f778(o->racer)->animPlayer, (s32)o->anims[19].anim, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 3;
        o->current = 0x13;
        return TRUE;
    }
    return FALSE;
}

BOOL RacerAnimator_PlayTrick(RacerAnimator *o)
{
    if (o->allStarState != 0) {
        return FALSE;
    }
    if (o->priority == 5) {
        return FALSE;
    }
    AnimPlayer_PlayDefault((s32)res_0202f778(o->racer)->animPlayer, 0);
    return start_0202f778(o);
}

static inline Model *res_0202f828(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

BOOL RacerAnimator_IsTrickDone(UnkStruct_0202f828 *o)
{
    UnkPl_0202f828 *p;
    BOOL busy;
    if (o->f114 != 0) {
        return TRUE;
    }
    if (o->f108 != 0x13) {
        return TRUE;
    }
    p = (UnkPl_0202f828 *)res_0202f828(o->f100)->animPlayer;
    if (p->f64 != 0 && p->f38 == o->f9c) {
        return FALSE;
    }
    busy = FALSE;
    if (p->f8 == o->f9c) {
        if (FX_Mul(p->f8->fc->f4 << 12, (*(UnkGlob_0202f828 *)&data_021067c0).f4) > p->f14) {
            busy = TRUE;
        }
    }
    return !busy;
}

void RacerAnimator_Reset(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x114) == 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x100);
        s32 v1 = 0xc50;
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x100) + 0xc50) != 0) {
            v1 = *(u32 *)((u8 *)t0 + (v1 - 0x4));
        } else {
            v1 = *(u32 *)((u8 *)t0 + 0x40);
        }
        ((s32 (*)())AnimPlayer_PlayDefault)(*(u32 *)((u8 *)v1 + 0x10), 0, t0);
        *(u32 *)((u8 *)p0 + 0x104) = 0;
        *(u32 *)((u8 *)p0 + 0x108) = 0xf;
        *(u32 *)((u8 *)p0 + 0x10c) = 0xf;
    }
}

static inline Model *res_0202f8ec(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202f8ec(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[21].anim != NULL && o->priority <= 7) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202f8ec(o->racer)->animPlayer, (s32)o->anims[21].anim, 2, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 7;
        o->current = 0x15;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_StartAllStar(RacerAnimator *o)
{
    if (o->allStarState == 0) {
        if (Racer_IsCameraTarget((s32)o->racer)) {
            CameraManager_ResetCurrent((u8 *)gRace->cameras);
        }
        o->allStarState = 1;
        start_0202f8ec(o);
    }
}

static inline Model *GetMdl_0202f980(Racer *o)
{
    if (o->isAllStarModelShown)
        return o->allStarModel;
    return o->base.model;
}

static inline BOOL Start_0202f980(RacerAnimator *p)
{
    if (p->isEnabled != 0 && p->anims[23].anim != 0 && p->priority <= 7) {
        AnimPlayer_Play((Obj_02004b18 *)GetMdl_0202f980(p->racer)->animPlayer, (s32)p->anims[23].anim, 2, 0x1000, p->priority == 0 ? 2 : 8, 0);
        p->priority = 7;
        p->current = 0x17;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_EndAllStar(RacerAnimator *p)
{
    if (p->allStarState != 3)
        return;
    p->allStarState = 4;
    if (!Start_0202f980(p))
        p->allStarState = 0;
    if (p->anims[24].anim == 0 && p->isEnabled != 0 && p->anims[14].anim != 0) {
        AnimPlayer_SetDefault(GetMdl_0202f980(p->racer)->animPlayer, (s32)p->anims[14].anim, 0x1000, 0);
        p->base = 0xe;
    }
}

static inline Model *res_0202fa48(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202fa48(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[30].anim != NULL && o->priority <= 7) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202fa48(o->racer)->animPlayer, (s32)o->anims[30].anim, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 7;
        o->current = 0x1e;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayAllStarAction(RacerAnimator *o)
{
    if (o->allStarState == 3) {
        start_0202fa48(o);
        if (o->racer->character == 7 && o->isEnabled != 0 && o->anims[25].anim != NULL) {
            AnimPlayer_SetDefault(res_0202fa48(o->racer)->animPlayer, (u32)o->anims[25].anim, 0x1000, 0);
            o->base = 0x19;
        }
    }
}

static inline Model *res_0202fb04(Racer *w)
{
    if (w->isAllStarModelShown != 0) {
        return w->allStarModel;
    }
    return w->base.model;
}

static inline BOOL start_0202fb04(RacerAnimator *o)
{
    if (o->isEnabled != 0 && o->anims[31].anim != NULL && o->priority <= 7) {
        AnimPlayer_Play((Obj_02004b18 *)res_0202fb04(o->racer)->animPlayer, (s32)o->anims[31].anim, 0, 0x1000, o->priority == 0 ? 2 : 8, 0);
        o->priority = 7;
        o->current = 0x1f;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_PlayAllStarAction2(RacerAnimator *o)
{
    if (o->allStarState == 3) {
        start_0202fb04(o);
        if (o->racer->character == 7 && o->isEnabled != 0 && o->anims[29].anim != NULL) {
            AnimPlayer_SetDefault(res_0202fb04(o->racer)->animPlayer, (u32)o->anims[29].anim, 0x1000, 0);
            o->base = 0x1d;
        }
    }
}

void RacerAnimator_LoadSharedAnim(RacerAnimator *o, s32 idx)
{
    s32 i;
    ModelAnim *p;
    s32 best;
    s32 minv;
    s32 t;
    p = ((UnkEnt_0202fbc0 *)&o->anims)[idx].f4;
    best = -1;
    minv = 1000000;
    if (p != NULL) {
        t = p->fileSize;
        for (i = 0; i < 8; i++) {
            if (sSharedAnimBufferUsed[i] == 0 && kSharedAnimBufferSizes[i] >= t && kSharedAnimBufferSizes[i] < minv) {
                best = i;
                minv = kSharedAnimBufferSizes[i];
            }
        }
        if (best >= 0) {
            ModelAnim_ReadInto(p, sSharedAnimBuffers.buffers[best], kSharedAnimBufferSizes[best]);
            sSharedAnimBufferUsed[best] = 1;
        }
    }
}

void RacerAnimator_ReleaseSharedAnims(RacerAnimator *o)
{
    s32 i;
    for (i = 25; i < 32; i++) {
        if (((UnkEnt_0202fc24 *)&o->anims)[i].f4 != NULL) {
            ModelAnim_ClearData(((UnkEnt_0202fc24 *)&o->anims)[i].f4);
        }
    }
    for (i = 0; i < 8; i++) {
        sSharedAnimBufferUsed[i] = 0;
    }
    if (o->racer->hasAllStarModel != 0 && ((UnkEnt_0202fc24 *)&o->anims)[22].f4 != NULL) {
        ModelAnim_ClearData(((UnkEnt_0202fc24 *)&o->anims)[22].f4);
    }
    if (((UnkEnt_0202fc24 *)&o->anims)[23].f4 != NULL) {
        ModelAnim_ClearData(((UnkEnt_0202fc24 *)&o->anims)[23].f4);
    }
    (*(UnkGlob_0202fc24 *)&sSharedAnimBuffers).f0 = 0;
    o->usesSharedBuffers = 0;
}

void RacerAnimator_PlayAtFrame(UnkStruct_0202fc90 *o, s32 idx, s32 arg)
{
    s32 v;
    if (idx < 32) {
        v = kRacerAnimPriority[idx];
    } else {
        v = 0;
    }
    if (o->f110 != 0 && o->tab[idx].f4 != NULL) {
        if (AnimPlayer_PlayAtFrame(o->f100->f40->f10, o->tab[idx].f4, 0, 0x1000, v == 0 ? 0 : 8, arg, 0)) {
            o->f104 = v;
            o->f108 = idx;
        }
    }
}
#pragma thumb reset

