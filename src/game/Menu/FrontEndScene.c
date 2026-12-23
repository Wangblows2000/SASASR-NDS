#include <nitro/types.h>
#include "game/Menu/FrontEndScene.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Trail.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Memory/Heap.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Items/Projectile.h"
#include "game/Menu/FrontEndModel.h"
#include "game/Racer/Racer.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx43.h"
#include "libs/NitroSDK/fx/fx_vec.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/Runtime/cplus/exception_support.h"
#ifdef PLATFORM_DC
#include "dc_vram.h"
#endif

typedef struct UnkStruct_0204966c_FrontEndModel_Unload UnkStruct_0204966c_FrontEndModel_Unload;

static inline void w56_vsub(const VecFx32 *a, const VecFx32 *b, VecFx32 *o) {
    fx32 z = a->z - b->z;
    fx32 y = a->y - b->y;
    fx32 x = a->x - b->x;
    o->x = x;
    o->z = z;
    o->y = y;
}

static inline void w56_vcpy(VecFx32 *o, const VecFx32 *a) {
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

#pragma thumb on
void FrontEndCamera_MoveTo(FrontEndCamera *o, VecFx32 *t, fx32 speed) {
    fx32 d[3];
    fx32 s[3];
    fx32 dist;
    fx32 n;
    s32 r;
    if (speed == 0) {
        w56_vcpy(&o->eye, t);
        w56_vcpy(&o->eyeStep, &gVecZero);
        o->eyeFrames = 0;
        return;
    }
    w56_vsub(t, &o->eye, (VecFx32 *)d);
    dist = VEC_Distance(t, &o->eye);
    r = 0;
    w56_vcpy(&o->eyeEnd, t);
    w56_vcpy(&o->eyeStep, &gVecZero);
    o->eyeFrames = 0;
    if (dist != 0) {
        n = ((fx32 (*)(fx32, fx32))FX_Div)(dist, speed);
        s[0] = ((fx32 (*)(fx32, fx32))FX_Div)(d[0], n);
        s[1] = ((fx32 (*)(fx32, fx32))FX_Div)(d[1], n);
        s[2] = ((fx32 (*)(fx32, fx32))FX_Div)(d[2], n);
        w56_vcpy(&o->eyeStep, (VecFx32 *)s);
        o->eyeFrames = n >> 12;
        if ((n & (s32)0xfffff000) > 0) r = 1;
        o->eyeFrames += r;
        if (o->eyeFrames == 0) o->eyeFrames = 1;
    }
}

void FrontEndCamera_LookAt(FrontEndCamera *o, VecFx32 *t, fx32 speed) {
    fx32 d[3];
    fx32 s[3];
    fx32 dist;
    fx32 n;
    s32 r;
    if (speed == 0) {
        w56_vcpy(&o->target, t);
        w56_vcpy(&o->targetStep, &gVecZero);
        o->targetFrames = 0;
        return;
    }
    w56_vsub(t, &o->target, (VecFx32 *)d);
    dist = VEC_Distance(t, &o->target);
    r = 0;
    w56_vcpy(&o->targetEnd, t);
    w56_vcpy(&o->targetStep, &gVecZero);
    o->targetFrames = 0;
    if (dist != 0) {
        n = ((fx32 (*)(fx32, fx32))FX_Div)(dist, speed);
        s[0] = ((fx32 (*)(fx32, fx32))FX_Div)(d[0], n);
        s[1] = ((fx32 (*)(fx32, fx32))FX_Div)(d[1], n);
        s[2] = ((fx32 (*)(fx32, fx32))FX_Div)(d[2], n);
        w56_vcpy(&o->targetStep, (VecFx32 *)s);
        o->targetFrames = n >> 12;
        if ((n & (s32)0xfffff000) > 0) r = 1;
        o->targetFrames += r;
        if (o->targetFrames == 0) o->targetFrames = 1;
    }
}

void FrontEndCamera_Update(FrontEndCamera *o) {
    s32 n = o->targetFrames;
    if (n > 0) {
        if (n <= 1) {
            o->target.x = o->targetEnd.x;
            o->target.y = o->targetEnd.y;
            o->target.z = o->targetEnd.z;
            o->targetStep.x = gVecZero.x;
            o->targetStep.y = gVecZero.y;
            o->targetStep.z = gVecZero.z;
            n = 0;
        } else {
            n--;
            o->target.x += o->targetStep.x;
            o->target.y += o->targetStep.y;
            o->target.z += o->targetStep.z;
        }
        o->targetFrames = n;
    }
    if (o->eyeFrames > 0) {
        if (o->eyeFrames <= 1) {
            o->eye.x = o->eyeEnd.x;
            o->eye.y = o->eyeEnd.y;
            o->eye.z = o->eyeEnd.z;
            o->eyeStep.x = gVecZero.x;
            o->eyeStep.y = gVecZero.y;
            o->eyeStep.z = gVecZero.z;
            o->eyeFrames = 0;
        } else {
            o->eye.x += o->eyeStep.x;
            o->eye.y += o->eyeStep.y;
            o->eye.z += o->eyeStep.z;
            o->eyeFrames--;
        }
    }
}

UnkStruct_02048f14 *FrontEndScene_ctor(UnkStruct_02048f14 *o) {
    s32 i;
    __cxa_vec_ctor((char *)o->arr, 2, 0xcc, ((void (*)(void *))FrontEndModel_ctor), ((void (*)(void *))FrontEndModel_dtor));
    o->f1a0 = 0;
    o->f1a4 = 0;
    w56_vcpy(&o->f1a8, &gVecZero);
    w56_vcpy(&o->f1b4, &gVecZero);
    w56_vcpy(&o->f1c0, &gVecZero);
    w56_vcpy(&o->f1cc, &gVecZero);
    o->f1d8 = FX_Mul(0x14000, 0x47);
    o->f1dc = 0;
    o->f1e0 = 0;
    o->f1e4 = 0;
    o->f1e8 = -0xa000;
    o->f1ec = 0xa000;
    o->f1f0 = 0xa000;
    w56_vcpy(&o->f1f4, &gVecUp);
    o->f0 = 0;
    for (i = 0; i < 2; i++) {
        o->f4[i] = 0;
    }
    return o;
}

static inline void removeAt(UnkStruct_02049010 *o, s32 i) {
    if (o->used[i]) {
        FrontEndModel_Unload((UnkStruct_0204966c_FrontEndModel_Unload *)&o->items[i]);
        o->used[(u32)i] = 0;
        o->count--;
    }
}

UnkStruct_02049010 *FrontEndScene_dtor(UnkStruct_02049010 *o) {
    s32 i;
    for (i = 0; i < 2; i++) {
        removeAt(o, i);
        o->count = 0;
    }
    AssetCache_Clear((UnkStruct_02005254 *)gAssetCache);
    Heap_ResetTemp();
    __cxa_vec_cleanup((char *)o->items, 2, 0xcc, ((void (*)(void *))FrontEndModel_dtor));
    return o;
}

void FrontEndScene_Clear(UnkStruct_02049068 *o) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            FrontEndModel_Unload((UnkStruct_0204966c_FrontEndModel_Unload *)&o->items[i]);
            o->used[i] = 0;
            o->count--;
        }
        o->count = 0;
    }
    AssetCache_Clear((UnkStruct_02005254 *)gAssetCache);
    Heap_ResetTemp();
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

static inline s32 findFree(UnkStruct_sndset_FrontEndScene_LoadModel *o) {
    s32 i;
    for (i = 0; o->used[i]; i++) {
    }
    return i;
}

void FrontEndScene_LoadModel(UnkStruct_sndset_FrontEndScene_LoadModel *o, const char *name) {
    NameHash h;
    h.hash = NameHash_FromString(&h, name);
    if (o->count < 2) {
        gHeapUseTemp = 1;
        {
            char buf[0x20] = {0};
            OS_SPrintf(buf, data_021082e8, name);
            ResourceManager_LoadPackage(gResourceManager, h, buf);
        }
        findFree(o);
        FrontEndModel_ResetRenderState((s32)&o->items[0]);
        FrontEndModel_Load((W56Elem *)&o->items[0], h, data_021082f0, h);
        o->used[0] = 1;
        o->count++;
        gHeapUseTemp = 0;
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void FrontEndScene_UnloadModel(UnkStruct_sndset_FrontEndScene_UnloadModel *o, NameHash key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.hash;
            if (*e == key.hash) {
                gHeapUseTemp = 1;
                FrontEndModel_Unload((UnkStruct_0204966c_FrontEndModel_Unload *)&o->items[i]);
                o->used[i] = 0;
                o->count--;
                gHeapUseTemp = 0;
                if (o->count == 0) {
                    AssetCache_Clear((UnkStruct_02005254 *)gAssetCache);
                    Heap_ResetTemp();
                }
                return;
            }
        }
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

UnkStruct_sndset_item *FrontEndScene_FindModel(UnkStruct_sndset_FrontEndScene_FindModel *o, NameHash key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.hash;
            if (*e == key.hash) {
                return &o->items[i];
            }
        }
    }
    return NULL;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void FrontEndScene_LoadAnim(UnkStruct_sndset_FrontEndScene_LoadAnim *o, NameHash key, u32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.hash;
            if (*e == key.hash) {
                gHeapUseTemp = 1;
                FrontEndModel_LoadAnim(&o->items[i], (const char *)a);
                gHeapUseTemp = 0;
                return;
            }
        }
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void FrontEndScene_UnloadAnim(UnkStruct_sndset_FrontEndScene_UnloadAnim *o, NameHash key, u32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.hash;
            if (*e == key.hash) {
                gHeapUseTemp = 1;
                FrontEndModel_UnloadAnim(&o->items[i], (const char *)a);
                gHeapUseTemp = 0;
                return;
            }
        }
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void FrontEndScene_SetDefaultAnim(UnkStruct_sndset_FrontEndScene_SetDefaultAnim *o, NameHash key, u32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.hash;
            if (*e == key.hash) {
                FrontEndModel_SetDefaultAnim(&o->items[i], (const char *)a);
                return;
            }
        }
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void FrontEndScene_PlayAnim(UnkStruct_sndset_FrontEndScene_PlayAnim *o, NameHash key, u32 a, u32 b) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.hash;
            if (*e == key.hash) {
                ((void (*)(FrontEndModel *, u32, u32))FrontEndModel_PlayAnim)(&o->items[i], a, b);
                return;
            }
        }
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void FrontEndScene_PlayDefaultAnim(UnkStruct_sndset_FrontEndScene_PlayDefaultAnim *o, NameHash key) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            u32 *e = &o->items[i].key.hash;
            if (*e == key.hash) {
                FrontEndModel_PlayDefaultAnim((s32)&o->items[i]);
                return;
            }
        }
    }
}

void FrontEndScene_MoveCamera(s32 p0, s32 p1, s32 p2) {
    FrontEndCamera_MoveTo((FrontEndCamera *)((u8 *)p0 + 0x1a0), (VecFx32 *)p1, p2);
}

void FrontEndScene_MoveCameraTarget(s32 p0, s32 p1, s32 p2) {
    FrontEndCamera_LookAt((FrontEndCamera *)((u8 *)p0 + 0x1a0), (VecFx32 *)p1, p2);
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void FrontEndScene_Update(UnkStruct_sndset_FrontEndScene_Update *o) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (o->used[i]) {
            FrontEndModel_Update(&o->items[i]);
        }
    }
    ((void (*)(void *))FrontEndCamera_Update)((u8 *)o + 0x1a0);
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

static inline void setCamera(UnkStruct_02049398 *o) {
    VecFx32 *at = &o->at;
    VecFx32 *up = &o->up;
    VecFx32 *pos = &o->pos;
    data_02126304.pos.x = pos->x;
    data_02126304.pos.y = pos->y;
    data_02126304.pos.z = pos->z;
    data_02126304.up.x = up->x;
    data_02126304.up.y = up->y;
    data_02126304.up.z = up->z;
    data_02126304.at.x = at->x;
    data_02126304.at.y = at->y;
    data_02126304.at.z = at->z;
    MTX_LookAt(pos, up, at, (fx32 *)data_02126150);
}

void FrontEndScene_Draw(UnkStruct_02049398 *o) {
    s32 i;
#ifdef PLATFORM_DC
    if (o->s.count > 0) {               /* every frame has both screens */
        Display *cam = gDisplay;
        dc_ui_model_view();
#else
    if ((*(u8 *)gDisplaySwapped) == 0 && o->s.count > 0) {
        Display *cam = gDisplay;
#endif
        cam->fovy = o->unk1d8;
        Display_UpdateProjection(cam);
        setCamera(o);
        data_02126184.unk7c &= ~0xe8;
        for (i = 0; i < 2; i++) {
            if (o->s.used[i]) {
                FrontEndModel_unk_0204a00c((s32)&o->s.items[i]);
            }
        }
    }
}

#pragma thumb reset

