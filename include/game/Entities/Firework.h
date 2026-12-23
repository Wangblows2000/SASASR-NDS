#ifndef GAME_ENTITIES_FIREWORK_H
#define GAME_ENTITIES_FIREWORK_H

#include <nitro/types.h>
#include "base.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx_g3c.h"

typedef struct Firework Firework;
typedef struct FireworkQuad FireworkQuad;
typedef struct FireworkResources FireworkResources;
typedef struct GXDLInfo GXDLInfo;
typedef struct Texture Texture;
typedef struct UnkCfg_0200fb14 UnkCfg_0200fb14;
typedef struct UnkObj_0200fb14 UnkObj_0200fb14;
typedef struct UnkTab_0200fb14 UnkTab_0200fb14;
typedef struct VecFx32 VecFx32;

struct Firework {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u8 unk_4[12];
    /* 010 */ u8 pad_10[0x40];
    /* 050 */ s32 waitFrames;  /* frames until the next burst, random 20..39; counts down while life is 0 */
    /* 054 */ fx32 scale;  /* starts at 0 */
    /* 058 */ fx32 growth;  /* added to scale each frame, random 2.5..3.0 */
    /* 05c */ fx32 life;  /* random 2.0..3.5 at the burst, 0 = not visible */
    /* 060 */ fx32 decay;  /* subtracted from life each frame, random 0.02..0.04 */
    /* 064 */ u16 color;  /* RGB555, shown while life >= 2.0 */
    /* 066 */ u16 fadeColor;  /* RGB555, blended in: color * life/2 + fadeColor * (1 - life/2) */
    /* 068 */ FireworkQuad *quad;  /* made in Init, render layer 1 */
};

struct FireworkQuad {
    /* 000 */ void *vtable;
    /* 004 */ u8 isVisible;  /* 1 */
    /* 005 */ u8 pad_5[0x3];
    /* 008 */ s32 trackSection;  /* 1 = always drawn (Drawable, seg11) */
    /* 00c */ s16 listIndex;  /* place in its layer, set by RenderList_Add; -1 = not in the list */
    /* 00e */ u8 lightMode;  /* 0 */
    /* 00f */ u8 layer;  /* 1; RenderList_Add writes it */
    /* 010 */ VecFx32 position;
    /* 01c */ u16 color;  /* written to DIF_AMB as diffuse, bit 15 set */
    /* 01e */ u8 pad_1e[0x2];
    /* 020 */ s32 alpha;  /* 0..31 polygon alpha; 0 = do not draw */
    /* 024 */ fx32 scale;  /* same factor for x, y, z */
};

struct FireworkResources {
    /* 000 */ void *displayList;  /* 200 bytes, new[] */
    /* 004 */ Texture *texture;  /* package "Common", item "Firework"; NULL = not loaded */
    /* 008 */ u32 displayListSize;  /* result of G3_EndMakeDL, DMA length in Draw */
    /* 00c */ GXDLInfo info;  /* size 14 */
};

struct UnkObj_0200fb14 {
    u8 pad0[4];
    VecFx32 pos;
    u8 pad10[0x40];
    s32 timer;
    s32 scale;
    s32 scaleVel;
    s32 life;
    s32 decay;
    u16 c0;
    u16 c1;
    FireworkQuad *out;
};

struct UnkCfg_0200fb14 {
    s32 min;
    s32 f4;
    s32 f8;
    s32 fc;
};

struct UnkTab_0200fb14 { u16 c[8]; };

#ifdef __cplusplus
extern "C" {
#endif

extern const UnkTab_0200fb14 kFireworkColors;
extern UnkCfg_0200fb14 kFireworkConstants;
extern s32 sFireworkTextureHeight;
extern s32 sFireworkTextureWidth;
extern s32 kFireworkTextureSizeT;
extern s32 kFireworkTextureSizeS;
extern u8 data_02103f70[];
extern u8 FireworkQuad_vtable[];
extern const char data_02103fe0[];
extern u8 data_02103fe8[];
extern FireworkResources sFireworkResources;
extern u8 sFireworkTypeHash[];
extern u8 sFireworkTypeHashGuard[];
extern u32 sFireworkTextureHeightGuard;
extern u32 sFireworkTextureWidthGuard;

FireworkQuad *FireworkQuad_ctor(FireworkQuad *self);
s32 FireworkQuad_dtor(u8 *p0);
s32 FireworkQuad_deletingDtor(u8 *p0);
void FireworkQuad_FreeResources(void);
void FireworkQuad_Draw(FireworkQuad *o);
s32 Firework_dtor(s32 p0);
s32 Firework_deletingDtor(s32 p0);
s32 Firework_Init(u8 *p0);
void Firework_Update(UnkObj_0200fb14 *o);
void Firework_GetTypeHash(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_FIREWORK_H */
