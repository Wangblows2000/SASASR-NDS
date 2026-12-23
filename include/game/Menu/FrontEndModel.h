#ifndef GAME_MENU_FRONTENDMODEL_H
#define GAME_MENU_FRONTENDMODEL_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct FrontEndModel FrontEndModel;
typedef struct FrontEndTween FrontEndTween;
typedef struct Model Model;
typedef struct ModelAnim ModelAnim;
typedef union MtxFx33 MtxFx33;
typedef struct NameHash NameHash;
typedef struct UnkStruct_0204966c_FrontEndModel_Unload UnkStruct_0204966c_FrontEndModel_Unload;
typedef struct VecFx32 VecFx32;
typedef struct W56Elem W56Elem;
typedef struct W56Vec W56Vec;

struct FrontEndTween {
    /* 000 */ VecFx32 step;
    /* 00c */ VecFx32 current;
    /* 018 */ VecFx32 target;
    /* 024 */ VecFx32 delta;  /* target - current when the move starts, not set by RotateTo, never read */
};

struct FrontEndModel {
    /* 000 */ FrontEndTween position;
    /* 030 */ FrontEndTween rotation;  /* radians, wrapped at 6488h */
    /* 060 */ VecFx32 drawPosition;
    /* 06c */ MtxFx33 drawRotation;
    /* 090 */ VecFx32 scale;
    /* 09c */ NameHash key;  /* key of the loaded name */
    /* 0a0 */ u32 unk_a0;  /* 5 at load, counted down by 0204a00c */
    /* 0a4 */ NameHash modelName;
    /* 0a8 */ Model *model;
    /* 0ac */ s32 animCount;
    /* 0b0 */ s32 animCapacity;  /* 4 */
    /* 0b4 */ ModelAnim **anims;
    /* 0b8 */ NameHash packageKey;
    /* 0bc */ s32 pendingTextureCount;  /* entries of this model in TextureSetupQueue */
    /* 0c0 */ u32 unk_c0;
    /* 0c4 */ void *textureResource;
    /* 0c8 */ NameHash textureKey;
};

struct W56Elem {
    FrontEndTween s0;
    FrontEndTween s1;
    VecFx32 f60;
    fx32 m[9];
    VecFx32 scale;
    s32 f9c, fa0, fa4;
    u8 *fa8;
    s32 fac, fb0;
    void **fb4;
    NameHash fb8;
    s32 fbc, fc0;
    u32 *fc4;
    s32 fc8;
};

struct W56Vec { fx32 x, y, z; };

#ifdef __cplusplus
extern "C" {
#endif

void FrontEndTween_Update(FrontEndTween *o);
FrontEndModel *FrontEndModel_ctor(FrontEndModel *o);
s32 FrontEndModel_dtor(s32 p0);
void FrontEndModel_ResetRenderState(s32 p0);
void FrontEndModel_Unload(UnkStruct_0204966c_FrontEndModel_Unload *o);
void FrontEndModel_Load(W56Elem *o, NameHash h, const char *name, NameHash x);
void FrontEndModel_LoadAnim(FrontEndModel *o, const char *name);
void FrontEndModel_UnloadAnim(FrontEndModel *o, const char *name);
void FrontEndModel_PlayAnim(FrontEndModel *o, const char *name, u8 flag);
void FrontEndModel_SetDefaultAnim(FrontEndModel *o, const char *name);
void FrontEndModel_PlayDefaultAnim(s32 p0);
void FrontEndModel_MoveTo(FrontEndModel *o, VecFx32 *p, u32 n);
void FrontEndModel_RotateTo(FrontEndModel *o, fx32 x, fx32 y, fx32 z, u32 n);
void FrontEndModel_MoveBy(FrontEndModel *o, VecFx32 *delta, u32 n);
void FrontEndModel_RotateYBy(FrontEndModel *o, fx32 y, u32 n);
void FrontEndModel_MakeRotation(void *self, fx32 *m, W56Vec *a);
void FrontEndModel_Update(FrontEndModel *o);
void FrontEndModel_unk_0204a00c(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_FRONTENDMODEL_H */
