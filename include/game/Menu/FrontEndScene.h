#ifndef GAME_MENU_FRONTENDSCENE_H
#define GAME_MENU_FRONTENDSCENE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Menu/FrontEndModel.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct FrontEndCamera FrontEndCamera;
typedef struct FrontEndModel FrontEndModel;
typedef struct FrontEndScene FrontEndScene;
typedef struct NameHash NameHash;
typedef struct UnkStruct_02048f14 UnkStruct_02048f14;
typedef struct UnkStruct_02049010 UnkStruct_02049010;
typedef struct UnkStruct_02049068 UnkStruct_02049068;
typedef struct UnkStruct_02049398 UnkStruct_02049398;
typedef struct UnkStruct_02126184_FrontEndScene_Draw UnkStruct_02126184_FrontEndScene_Draw;
typedef struct UnkStruct_02126304 UnkStruct_02126304;
typedef struct UnkStruct_sndset_FrontEndScene_Draw UnkStruct_sndset_FrontEndScene_Draw;
typedef struct UnkStruct_sndset_FrontEndScene_FindModel UnkStruct_sndset_FrontEndScene_FindModel;
typedef struct UnkStruct_sndset_FrontEndScene_LoadAnim UnkStruct_sndset_FrontEndScene_LoadAnim;
typedef struct UnkStruct_sndset_FrontEndScene_LoadModel UnkStruct_sndset_FrontEndScene_LoadModel;
typedef struct UnkStruct_sndset_FrontEndScene_PlayAnim UnkStruct_sndset_FrontEndScene_PlayAnim;
typedef struct UnkStruct_sndset_FrontEndScene_PlayDefaultAnim UnkStruct_sndset_FrontEndScene_PlayDefaultAnim;
typedef struct UnkStruct_sndset_FrontEndScene_SetDefaultAnim UnkStruct_sndset_FrontEndScene_SetDefaultAnim;
typedef struct UnkStruct_sndset_FrontEndScene_UnloadAnim UnkStruct_sndset_FrontEndScene_UnloadAnim;
typedef struct UnkStruct_sndset_FrontEndScene_UnloadModel UnkStruct_sndset_FrontEndScene_UnloadModel;
typedef struct UnkStruct_sndset_FrontEndScene_Update UnkStruct_sndset_FrontEndScene_Update;
typedef struct UnkStruct_sndset_item UnkStruct_sndset_item;
typedef struct VecFx32 VecFx32;

struct FrontEndCamera {
    /* 000 */ s32 eyeFrames;
    /* 004 */ s32 targetFrames;
    /* 008 */ VecFx32 targetEnd;
    /* 014 */ VecFx32 eyeEnd;
    /* 020 */ VecFx32 targetStep;
    /* 02c */ VecFx32 eyeStep;
    /* 038 */ fx32 fovy;  /* 20 degrees in radians */
    /* 03c */ VecFx32 target;
    /* 048 */ VecFx32 eye;  /* default (-10, 10, 10) */
    /* 054 */ VecFx32 up;  /* gVecUp */
};

struct FrontEndScene {
    /* 000 */ s32 modelCount;
    /* 004 */ u8 used[2];
    /* 006 */ u8 pad_006[2];
    /* 008 */ FrontEndModel models[2];
    /* 1a0 */ FrontEndCamera camera;
};

struct UnkStruct_02049068 {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

struct UnkStruct_sndset_FrontEndScene_Draw {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

struct UnkStruct_02049398 {
    UnkStruct_sndset_FrontEndScene_Draw s;
    u8 pad1a0[0x1d8 - sizeof(UnkStruct_sndset_FrontEndScene_Draw)];
    u32 unk1d8;
    VecFx32 at;
    VecFx32 pos;
    VecFx32 up;
};

struct UnkStruct_02126304 {
    u8 pad0[0x40];
    VecFx32 pos;
    VecFx32 up;
    VecFx32 at;
};

struct UnkStruct_02126184_FrontEndScene_Draw {
    u8 pad0[0x7c];
    u32 unk7c;
};

struct UnkStruct_sndset_item {
    u8 pad0[0x9c];
    NameHash key;
    u8 padA0[0xcc - 0xa0];
};

struct UnkStruct_sndset_FrontEndScene_FindModel {
    s32 count;
    u8 used[4];
    UnkStruct_sndset_item items[2];
};

struct UnkStruct_sndset_FrontEndScene_LoadAnim {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

struct UnkStruct_sndset_FrontEndScene_LoadModel {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

struct UnkStruct_sndset_FrontEndScene_PlayAnim {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

struct UnkStruct_sndset_FrontEndScene_PlayDefaultAnim {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

struct UnkStruct_sndset_FrontEndScene_SetDefaultAnim {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

struct UnkStruct_sndset_FrontEndScene_UnloadAnim {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

struct UnkStruct_sndset_FrontEndScene_UnloadModel {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

struct UnkStruct_sndset_FrontEndScene_Update {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

struct UnkStruct_02048f14 {
    s32 f0;
    u8 f4[2];
    u8 pad6[2];
    u8 arr[2][0xcc];
    s32 f1a0;
    s32 f1a4;
    VecFx32 f1a8;
    VecFx32 f1b4;
    VecFx32 f1c0;
    VecFx32 f1cc;
    fx32 f1d8;
    s32 f1dc;
    s32 f1e0;
    s32 f1e4;
    fx32 f1e8;
    fx32 f1ec;
    fx32 f1f0;
    VecFx32 f1f4;
};

struct UnkStruct_02049010 {
    s32 count;
    u8 used[4];
    FrontEndModel items[2];
};

#ifdef __cplusplus
extern "C" {
#endif

extern VecFx32 gVecUp;
extern char data_021082e8[];
extern char data_021082f0[];
extern u8 gDisplaySwapped[];
extern u8 data_02126150[];
extern UnkStruct_02126184_FrontEndScene_Draw data_02126184;
extern UnkStruct_02126304 data_02126304;

void FrontEndCamera_MoveTo(FrontEndCamera *o, VecFx32 *t, fx32 speed);
void FrontEndCamera_LookAt(FrontEndCamera *o, VecFx32 *t, fx32 speed);
void FrontEndCamera_Update(FrontEndCamera *o);
UnkStruct_02048f14 *FrontEndScene_ctor(UnkStruct_02048f14 *o);
UnkStruct_02049010 *FrontEndScene_dtor(UnkStruct_02049010 *o);
void FrontEndScene_Clear(UnkStruct_02049068 *o);
void FrontEndScene_LoadModel(UnkStruct_sndset_FrontEndScene_LoadModel *o, const char *name);
void FrontEndScene_UnloadModel(UnkStruct_sndset_FrontEndScene_UnloadModel *o, NameHash key);
UnkStruct_sndset_item *FrontEndScene_FindModel(UnkStruct_sndset_FrontEndScene_FindModel *o, NameHash key);
void FrontEndScene_LoadAnim(UnkStruct_sndset_FrontEndScene_LoadAnim *o, NameHash key, u32 a);
void FrontEndScene_UnloadAnim(UnkStruct_sndset_FrontEndScene_UnloadAnim *o, NameHash key, u32 a);
void FrontEndScene_SetDefaultAnim(UnkStruct_sndset_FrontEndScene_SetDefaultAnim *o, NameHash key, u32 a);
void FrontEndScene_PlayAnim(UnkStruct_sndset_FrontEndScene_PlayAnim *o, NameHash key, u32 a, u32 b);
void FrontEndScene_PlayDefaultAnim(UnkStruct_sndset_FrontEndScene_PlayDefaultAnim *o, NameHash key);
void FrontEndScene_MoveCamera(s32 p0, s32 p1, s32 p2);
void FrontEndScene_MoveCameraTarget(s32 p0, s32 p1, s32 p2);
void FrontEndScene_Update(UnkStruct_sndset_FrontEndScene_Update *o);
void FrontEndScene_Draw(UnkStruct_02049398 *o);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_FRONTENDSCENE_H */
