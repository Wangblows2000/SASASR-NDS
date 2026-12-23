#ifndef ENGINE_GRAPHICS_UI_UIPARTICLES_H
#define ENGINE_GRAPHICS_UI_UIPARTICLES_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Resource/ParamFile.h"

typedef struct UiKeyframe UiKeyframe;
typedef struct UiKeyframeTrack UiKeyframeTrack;
typedef struct UiObject UiObject;
typedef struct UiParticleKeyframe UiParticleKeyframe;
typedef struct UiParticlePool UiParticlePool;
typedef struct UiParticles UiParticles;
typedef struct UiParticlesDef UiParticlesDef;
typedef struct UiPointer UiPointer;
typedef struct UnkDef_020642c0 UnkDef_020642c0;
typedef struct UnkStruct_020642c0 UnkStruct_020642c0;
typedef struct W20Obj W20Obj;

struct UiParticleKeyframe {
    /* 000 */ UiKeyframe base;
    /* 028 */ u32 unk_28[15];  /* emitter values, seg24 and seg26 */
};

struct UiParticles {
    /* 000 */ UiObject base;
    /* 11c */ UiParticleKeyframe settings;  /* current values, written by ApplyAnimFrame */
    /* 180 */ UiParticlesDef *particlesDef;
    /* 184 */ u32 unk_184;  /* never touched here */
    /* 188 */ UiParticlePool *particles;  /* NULL without a package */
};

struct UiParticlesDef {
    /* 000 */ StringKey textureKey;  /* searched in the loaded PTEX textures gUiTextures */
    /* 004 */ StringKey trackKey;
    /* 008 */ StringKey pointerKey;  /* 0 = none */
    /* 00c */ u8 unk_c[8];
    /* 014 */ UiKeyframeTrack *track;  /* set by the constructor */
    /* 018 */ UiPointer *pointer;  /* set by the constructor and by ResolveLinks */
    /* 01c */ u32 unk_1c;
    /* 020 */ u32 maxParticles;  /* arrays of 8 and e bytes per particle in 020699d4 */
    /* 024 */ u32 unk_24;
    /* 028 */ u32 layer;  /* GetLayer */
};

struct UnkDef_020642c0 {
    u8 pad0[8];
    UiParticlesDef *f8;
    u8 *fc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 UiParticles_vtable[];

UnkStruct_020642c0 *UiParticles_ctor(UnkStruct_020642c0 *p, UnkDef_020642c0 *def);
s32 UiParticles_dtor(u8 *p0);
s32 UiParticles_deletingDtor(u8 *p0);
void UiParticles_ResolveLinks(s32 p0);
s32 UiParticles_Draw(s32 p0);
s32 UiParticles_GetSize(void);
void UiParticles_Update(void);
void UiParticles_ApplyAnimFrame(W20Obj *p);
BOOL UiParticles_PlayAnimTo(W20Obj *p, s32 a, s32 b);
BOOL UiParticles_PlayAnim(W20Obj *p, s32 a, s32 b, s32 c, u8 d, s32 e);
BOOL UiParticles_SampleAnimAtLabel(W20Obj *p, s32 a, s32 b);
void UiParticles_RemoveFromUpdateList(void);
s32 UiParticles_GetLayer(s32 p0);
s32 UiParticles_GetDef(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIPARTICLES_H */
