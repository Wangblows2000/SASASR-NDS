#ifndef ENGINE_SPRITE_SPRITERENDERER_H
#define ENGINE_SPRITE_SPRITERENDERER_H

#include <nitro/types.h>
#include "base.h"

typedef struct Obj_0203e9a4 Obj_0203e9a4;
typedef struct Pair_0203e9a4 Pair_0203e9a4;
typedef struct UnkA_0203eb04 UnkA_0203eb04;
typedef struct UnkB_0203eb04 UnkB_0203eb04;
typedef struct UnkBox_0203eb04 UnkBox_0203eb04;
typedef struct UnkC_0203eb04 UnkC_0203eb04;

struct Pair_0203e9a4 {
    s32 x;
    s32 y;
};

struct Obj_0203e9a4 {
    Pair_0203e9a4 pos;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u8 pad18[0x10];
    void *f28;
    void *f2c;
    s32 f30;
    void *f34;
};

struct UnkBox_0203eb04 {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
};

struct UnkA_0203eb04 {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    UnkBox_0203eb04 f8;
};

struct UnkB_0203eb04 {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
};

struct UnkC_0203eb04 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern const Pair_0203e9a4 kSubSurfacePos;
extern u8 sOamUpdatePending[];
extern u8 sOamManagerSub[];
extern u8 sOamManagerMain[];
extern Obj_0203e9a4 sSurfaceSub;
extern Obj_0203e9a4 sSurfaceMain;

void SpriteRenderer_Init(void);
void SpriteRenderer_EntryOamMain(s32 p0, s32 p1);
void SpriteRenderer_EntryOamSub(s32 p0, s32 p1);
void SpriteRenderer_EntryAffineMain(s32 p0);
void SpriteRenderer_EntryAffineSub(s32 p0);
BOOL SpriteRenderer_CullCellMain(UnkA_0203eb04 *a, UnkB_0203eb04 *b, UnkC_0203eb04 *c);
BOOL SpriteRenderer_CullCellSub(UnkA_0203eb04 *a, UnkB_0203eb04 *b, UnkC_0203eb04 *c);
BOOL SpriteRenderer_IsCellVisible(UnkA_0203eb04 *a, UnkB_0203eb04 *b, UnkC_0203eb04 *c);
void SpriteRenderer_Begin(void);
void SpriteRenderer_End(void);
void SpriteRenderer_ClearOam(void);
void SpriteRenderer_ApplyOam(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_SPRITERENDERER_H */
