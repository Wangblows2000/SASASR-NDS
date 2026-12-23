#ifndef ENGINE_GRAPHICS_TRAIL_H
#define ENGINE_GRAPHICS_TRAIL_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/RenderList.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Drawable Drawable;
typedef struct Entity Entity;
typedef struct Projectile Projectile;
typedef struct Tex_01fff480 Tex_01fff480;
typedef struct Trail Trail;
typedef struct UnkStruct_01fff480 UnkStruct_01fff480;
typedef struct VecFx32 VecFx32;

#define TRAIL_POINT_COUNT 32

struct Trail {
    /* 000 */ Drawable base;
    /* 010 */ Entity *target;  /* object it follows: position +4, rotation +10 */
    /* 014 */ VecFx32 points[TRAIL_POINT_COUNT];  /* world places >> 10 */
    /* 194 */ VecFx32 offset;  /* from the target, in its own axes */
    /* 1a0 */ s32 length;  /* number of points drawn (31 for the all-star trails) */
    /* 1a4 */ s32 head;  /* index of the newest point in the ring */
    /* 1a8 */ s32 frameCounter;  /* a new point is stored every 4th frame */
    /* 1ac */ u16 colour;  /* RGB555 */
    /* 1ae */ u8 pad_1ae[0x2];
    /* 1b0 */ void *texture;  /* "trail" from CommonEffects */
};

struct Tex_01fff480 {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
};

struct UnkStruct_01fff480 {
    const void *vtbl;           /* 0x000 */
    u8 pad4[0xc];
    Entity *src;          /* 0x010 */
    VecFx32 pts[32];       /* 0x014 */
    VecFx32 offset;        /* 0x194 */
    s32 f1a0;                   /* 0x1a0 */
    s32 f1a4;                   /* 0x1a4 */
    s32 f1a8;                   /* 0x1a8 */
    u16 f1ac;                   /* 0x1ac */
    u8 pad1ae[2];
    Tex_01fff480 *tex;          /* 0x1b0 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern VecFx32 gVecZero;
extern fx32 kTrailHalfWidth;
extern u8 Trail_vtable[];
extern char data_02107f30[];
extern char data_02107f38[];
extern char data_02107f48[];

void Trail_Draw(UnkStruct_01fff480 *p, s32 n);
Trail *Trail_ctor(Trail *p, Projectile *src, s32 a2, u16 a3, const VecFx32 *pos);
s32 Trail_dtor(u8 *p0);
s32 Trail_deletingDtor(u8 *p0);
void Trail_Reset(Trail *p);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_TRAIL_H */
