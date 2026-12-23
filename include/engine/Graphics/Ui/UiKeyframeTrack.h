#ifndef ENGINE_GRAPHICS_UI_UIKEYFRAMETRACK_H
#define ENGINE_GRAPHICS_UI_UIKEYFRAMETRACK_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/ParamFile.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UiKeyframe UiKeyframe;
typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UnkCol_020628c0 UnkCol_020628c0;
typedef struct UnkKey_020628c0 UnkKey_020628c0;
typedef struct UnkStruct_02062b60 UnkStruct_02062b60;
typedef struct UnkStruct_02062b60_Ent UnkStruct_02062b60_Ent;
typedef struct UnkStruct_func_020627c8 UnkStruct_func_020627c8;
typedef struct UnkStruct_func_020627ec UnkStruct_func_020627ec;
typedef struct UnkStruct_func_020627ec_Ent UnkStruct_func_020627ec_Ent;
typedef struct UnkStruct_func_02062810 UnkStruct_func_02062810;
typedef struct UnkStruct_func_02062810_Ent UnkStruct_func_02062810_Ent;
typedef struct UnkStruct_func_02062834 UnkStruct_func_02062834;
typedef struct UnkStruct_func_02062834_Ent UnkStruct_func_02062834_Ent;
typedef struct UnkStruct_func_02062868 UnkStruct_func_02062868;
typedef struct UnkStruct_func_02062868_Ent UnkStruct_func_02062868_Ent;
typedef struct UnkStruct_func_0206289c UnkStruct_func_0206289c;
typedef struct UnkTrack_020628c0 UnkTrack_020628c0;
typedef struct UnkTrack_02062c40 UnkTrack_02062c40;

typedef enum UiKeyframeTrackType {
    UITRACK_PLAIN = 0,
    UITRACK_GOURAUD = 2
} UiKeyframeTrackType;

struct UiKeyframe {
    /* 000 */ StringKey key;  /* name: KEYFRAME_0 = 5e391a57, KEYFRAME_1 = e2be7156, KEYFRAME_2 = e33aacae, KEYFRAME_3 = 60b3298d, KEYFRAME_4 = 28c201e8, KEYFRAME_5 = 76a32e3b, KEYFRAME_6 = bd58e5bb, KEYFRAME_8 = 35e134fe, or ANIMIN_START, OFF and so on */
    /* 004 */ u32 frame;  /* time in frames */
    /* 008 */ u8 r;
    /* 009 */ u8 g;
    /* 00a */ u8 b;
    /* 00b */ u8 a;  /* 0 = invisible, 255 = opaque */
    /* 00c */ fx32 x;
    /* 010 */ fx32 y;
    /* 014 */ fx32 scaleX;  /* the drawing code multiplies the track size by it */
    /* 018 */ fx32 scaleY;
    /* 01c */ u16 unk_1c;  /* copied, 0 in every file */
    /* 01e */ u16 isShown;  /* 0 or 1; not interpolated, the next key's value is taken when its frame is reached */
    /* 020 */ fx32 rotation;  /* radians for the group matrix; not 0 in 41 of 6632 keyframes */
    /* 024 */ s32 depth;  /* second sort key of the draw list, added to the parent's; 0 in every file */
};

struct UiKeyframeTrack {
    /* 000 */ StringKey key;  /* same key as the object in most files */
    /* 004 */ void *keyframes;  /* UiKeyframe, UiGouraudKeyframe or UiParticleKeyframe array, sorted by frame */
    /* 008 */ u16 count;
    /* 00a */ u16 type;  /* UiKeyframeTrackType */
    /* 00c */ fx32 width;  /* unscaled size of the object as a fraction of the screen */
    /* 010 */ fx32 height;
};

struct UnkTrack_02062c40 {
    u8 pad0[4];
    UiKeyframe *keys;
    u16 count;
};

struct UnkCol_020628c0 {
    u8 b[16];
};

struct UnkKey_020628c0 {
    UiKeyframe base;
    UnkCol_020628c0 col;
};

struct UnkTrack_020628c0 {
    u8 pad0[4];
    UnkKey_020628c0 *keys;
    u16 count;
};

struct UnkStruct_02062b60_Ent {
    u32 f0;
    u32 key;
    u8 pad8[0x5c];
};

struct UnkStruct_02062b60 {
    u32 f0;
    UnkStruct_02062b60_Ent *ent;
    u16 count;
};

struct UnkStruct_func_02062810_Ent {
    u32 key;
    u8 pad4[0x38 - 4];
};

struct UnkStruct_func_02062810 {
    u32 f0;
    UnkStruct_func_02062810_Ent *ent;
    u16 count;
};

struct UnkStruct_func_02062868_Ent {
    u32 f0;
    u32 key;
    u8 pad8[0x38 - 8];
};

struct UnkStruct_func_02062868 {
    u32 f0;
    UnkStruct_func_02062868_Ent *ent;
    u16 count;
};

struct UnkStruct_func_020627c8 {
    u32 f0;
    UiKeyframe *ent;
    u16 count;
};

struct UnkStruct_func_0206289c {
    u32 f0;
    UiKeyframe *ent;
    u16 count;
};

struct UnkStruct_func_020627ec_Ent {
    u32 key;
    u8 pad4[0x64 - 4];
};

struct UnkStruct_func_020627ec {
    u32 f0;
    UnkStruct_func_020627ec_Ent *ent;
    u16 count;
};

struct UnkStruct_func_02062834_Ent {
    u32 f0;
    u32 key;
    u8 pad8[0x64 - 8];
};

struct UnkStruct_func_02062834 {
    u32 f0;
    UnkStruct_func_02062834_Ent *ent;
    u16 count;
};

#ifdef __cplusplus
extern "C" {
#endif

s32 UiKeyframeTrack_GetKeyframe(u8 *p0, s32 p1);
UiKeyframe *UiKeyframeTrack_FindKeyframe(const UnkStruct_func_020627c8 *t, u32 key);
UnkStruct_func_020627ec_Ent *UiKeyframeTrack_FindParticleKeyframe(const UnkStruct_func_020627ec *t, u32 key);
UnkStruct_func_02062810_Ent *UiKeyframeTrack_FindGouraudKeyframe(const UnkStruct_func_02062810 *t, u32 key);
UnkStruct_func_02062834_Ent *UiKeyframeTrack_FindParticleKeyframeByFrame(const UnkStruct_func_02062834 *t, u32 key);
UnkStruct_func_02062868_Ent *UiKeyframeTrack_FindGouraudKeyframeByFrame(const UnkStruct_func_02062868 *t, u32 key);
UiKeyframe *UiKeyframeTrack_FindKeyframeForEdit(UnkStruct_func_0206289c *t, u32 key);
void UiKeyframeTrack_EvaluateGouraud(UnkTrack_020628c0 *t, UiKeyframe *outA, UnkKey_020628c0 *outB, u32 time, s32 mode, u8 flags);
void UiDrawLayer_RequestFullSort(void);
s32 LerpU8(s32 p0, s32 p1, s32 p2);
void UiKeyframeTrack_EvaluateParticle(UnkStruct_02062b60 *t, void *out, void *out2, u32 key);
s32 UiParticleKeyframe_Copy(u8 *p0, u8 *p1);
void UiKeyframeTrack_Evaluate(UnkTrack_02062c40 *t, UiKeyframe *out, u32 time, s32 mode, u8 flags);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIKEYFRAMETRACK_H */
