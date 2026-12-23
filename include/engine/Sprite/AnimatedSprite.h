#ifndef ENGINE_SPRITE_ANIMATEDSPRITE_H
#define ENGINE_SPRITE_ANIMATEDSPRITE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Sprite/Sprite.h"

typedef struct AnimatedSprite AnimatedSprite;
typedef struct CellAnim CellAnim;
typedef struct Sprite Sprite;

struct AnimatedSprite {
    /* 000 */ Sprite base;
    /* 044 */ CellAnim *cellAnim;  /* owned; null when the package has no "CellAnim" */
    /* 048 */ s32 unk_48;  /* 0, no reader found */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 AnimatedSprite_vtable[];

AnimatedSprite *AnimatedSprite_ctor(AnimatedSprite *p, s32 a, s32 b, s32 c, s32 d);
AnimatedSprite *AnimatedSprite_dtor(AnimatedSprite *p);
AnimatedSprite *AnimatedSprite_deletingDtor(AnimatedSprite *p);
void AnimatedSprite_DrawCell(u8 *p0);
void AnimatedSprite_LoadVram(u8 *p0);
void AnimatedSprite_UnloadVram(u8 *p0);
void AnimatedSprite_Update(u8 *p0, s32 p1);
void AnimatedSprite_SetAnimation(u8 *p0, s32 p1, s32 p2);
void AnimatedSprite_SetFrame(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_ANIMATEDSPRITE_H */
