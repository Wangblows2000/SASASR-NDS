#include <nitro/types.h>
#include "game/Menu/ScriptScene.h"
#include "engine/Core/NameHash.h"
#include "game/Menu/FrontEndModel.h"
#include "game/Menu/FrontEndScene.h"
#include "game/Menu/FrontEndScreen.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

void ScriptScene_RemoveAllModels(void) {
    FrontEndScene_Clear((UnkStruct_02049068 *)*(u32 *)((u8 *)&gFrontEndScene));
}

void ScriptScene_AddModel(s32 p0, u8 *p1) {
    FrontEndScene_LoadModel((UnkStruct_sndset_FrontEndScene_LoadModel *)*(u32 *)((u8 *)&gFrontEndScene), (const char *)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc)));
}

void ScriptScene_RemoveModel(void *o, UnkMsg_0204c5f0 *m) {
    NameHash h;
    h.hash = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_UnloadModel((UnkStruct_sndset_FrontEndScene_UnloadModel *)gFrontEndScene, h);
}

void ScriptScene_LoadAnim(void *o, UnkMsg_0204c610 *m) {
    NameHash h;
    h.hash = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_LoadAnim((UnkStruct_sndset_FrontEndScene_LoadAnim *)gFrontEndScene, h, m->fc->f4);
}

void ScriptScene_UnloadAnim(void *o, UnkMsg_0204c638 *m) {
    NameHash h;
    h.hash = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_UnloadAnim((UnkStruct_sndset_FrontEndScene_UnloadAnim *)gFrontEndScene, h, m->fc->f4);
}

void ScriptScene_SetDefaultAnim(void *o, UnkMsg_0204c660 *m) {
    NameHash h;
    h.hash = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_SetDefaultAnim((UnkStruct_sndset_FrontEndScene_SetDefaultAnim *)gFrontEndScene, h, m->fc->f4);
}

void ScriptScene_PlayAnimOnce(void *o, UnkMsg_0204c688 *m) {
    NameHash h;
    h.hash = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_PlayAnim((UnkStruct_sndset_FrontEndScene_PlayAnim *)gFrontEndScene, h, m->fc->f4, 0);
}

void ScriptScene_PlayAnimLooped(void *o, UnkMsg_0204c6b4 *m) {
    NameHash h;
    h.hash = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_PlayAnim((UnkStruct_sndset_FrontEndScene_PlayAnim *)gFrontEndScene, h, m->fc->f4, 1);
}

void ScriptScene_PlayDefaultAnim(void *o, UnkMsg_0204c6e0 *m) {
    NameHash h;
    h.hash = NameHash_FromString(&h, m->fc->f0);
    FrontEndScene_PlayDefaultAnim((UnkStruct_sndset_FrontEndScene_PlayDefaultAnim *)gFrontEndScene, h);
}
#pragma thumb reset

#define W56_F2FX(f) ((fx32)((f) > 0.0f ? (f) * 4096.0f + 0.5f : (f) * 4096.0f - 0.5f))

static inline void w56_vset(VecFx32 *o, fx32 x, fx32 y, fx32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

#pragma thumb on
void ScriptScene_MoveModelTo(void *self, UnkReq_0204c700 *req) {
    NameHash h;
    VecFx32 v;
    void *obj;
    h.hash = NameHash_FromString(&h, req->args->name);
    obj = FrontEndScene_FindModel((UnkStruct_sndset_FrontEndScene_FindModel *)gFrontEndScene, h);
    if (obj != 0) {
        UnkArgs_0204c700 *a = req->args;
        w56_vset(&v, W56_F2FX(a->x), W56_F2FX(a->y), W56_F2FX(a->z));
        if (req->argc > 4) {
            FrontEndModel_MoveTo(obj, &v, req->args->n);
        } else {
            FrontEndModel_MoveTo(obj, &v, 0);
        }
    }
}

void ScriptScene_RotateModelTo(void *self, UnkReq_0204c7e8 *req) {
    NameHash h;
    void *obj;
    h.hash = NameHash_FromString(&h, req->args->name);
    obj = FrontEndScene_FindModel((UnkStruct_sndset_FrontEndScene_FindModel *)gFrontEndScene, h);
    if (obj != 0) {
        fx32 x = FX_Mul(W56_F2FX(req->args->x), 0x47);
        fx32 y = FX_Mul(W56_F2FX(req->args->y), 0x47);
        fx32 z = FX_Mul(W56_F2FX(req->args->z), 0x47);
        if (req->argc > 4) {
            FrontEndModel_RotateTo(obj, x, y, z, req->args->n);
        } else {
            FrontEndModel_RotateTo(obj, x, y, z, 0);
        }
    }
}

void ScriptScene_MoveModelBy(void *self, UnkReq_0204c8ec *req) {
    NameHash h;
    VecFx32 v;
    void *obj;
    h.hash = NameHash_FromString(&h, req->args->name);
    obj = FrontEndScene_FindModel((UnkStruct_sndset_FrontEndScene_FindModel *)gFrontEndScene, h);
    if (obj != 0) {
        UnkArgs_0204c8ec *a = req->args;
        w56_vset(&v, W56_F2FX(a->x), W56_F2FX(a->y), W56_F2FX(a->z));
        if (req->argc > 4) {
            FrontEndModel_MoveBy(obj, &v, req->args->n);
        }
    }
}

void ScriptScene_RotateModelYBy(void *o, UnkMsg_0204c9c8 *m) {
    NameHash h;
    void *p;
    h.hash = NameHash_FromString(&h, m->fc->f0);
    p = FrontEndScene_FindModel((UnkStruct_sndset_FrontEndScene_FindModel *)gFrontEndScene, h);
    if (p != NULL) {
        UnkArgs_0204c9c8 *a = m->fc;
        s32 v = FX_Mul((fx32)(a->f4 > 0 ? a->f4 * 4096.0f + 0.5f : a->f4 * 4096.0f - 0.5f), 0x47);
        FrontEndModel_RotateYBy(p, v, m->fc->f8);
    }
}

void ScriptScene_MoveCamera(void *self, UnkReq_0204ca38 *req) {
    VecFx32 v;
    {
        UnkArgs_0204ca38 *a = req->args;
        fx32 z = W56_F2FX(a->z);
        fx32 y = W56_F2FX(a->y);
        UnkArgs_0204ca38 *b = *(UnkArgs_0204ca38 *volatile *)&req->args;
        w56_vset(&v, W56_F2FX(b->x), y, z);
    }
    if (req->argc > 3) {
        FrontEndScene_MoveCamera((s32)gFrontEndScene, (s32)&v, W56_F2FX(req->args->w));
    } else {
        FrontEndScene_MoveCamera((s32)gFrontEndScene, (s32)&v, 0);
    }
}

void ScriptScene_MoveCameraTarget(void *self, UnkReq_0204cb3c *req) {
    VecFx32 v;
    {
        UnkArgs_0204cb3c *a = req->args;
        fx32 z = W56_F2FX(a->z);
        fx32 y = W56_F2FX(a->y);
        UnkArgs_0204cb3c *b = *(UnkArgs_0204cb3c *volatile *)&req->args;
        w56_vset(&v, W56_F2FX(b->x), y, z);
    }
    if (req->argc > 3) {
        FrontEndScene_MoveCameraTarget((s32)gFrontEndScene, (s32)&v, W56_F2FX(req->args->w));
    } else {
        FrontEndScene_MoveCameraTarget((s32)gFrontEndScene, (s32)&v, 0);
    }
}
#pragma thumb reset

