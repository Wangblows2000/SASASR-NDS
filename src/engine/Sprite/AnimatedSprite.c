#include <nitro/types.h>
#include "engine/Sprite/AnimatedSprite.h"
#include "engine/Sprite/CellAnim.h"
#include "engine/Sprite/Sprite.h"
#include "libs/NitroSystem/g2d/g2d_CellAnimation.h"
#include "libs/NitroSystem/g2d/g2d_NAN_load.h"
#include "libs/NitroSystem/g2d/g2d_Renderer.h"

#pragma thumb on
AnimatedSprite *AnimatedSprite_ctor(AnimatedSprite *p, s32 a, s32 b, s32 c, s32 d)
{
    Sprite_ctorBase((Sprite *)p, a, b, c);
    p->base.vtable = (void **)AnimatedSprite_vtable;
    p->cellAnim = (CellAnim *)d;
    p->unk_48 = 0;
    return p;
}

void _ZdlPv(void *);

AnimatedSprite *AnimatedSprite_dtor(AnimatedSprite *p) {
    void *x;
    p->base.vtable = (void **)AnimatedSprite_vtable;
    x = p->cellAnim;
    if (x != NULL) {
        if (x != NULL) {
            CellAnim_dtor(x);
            _ZdlPv(x);
        }
        p->cellAnim = NULL;
    }
    ((void (*)(void *))Sprite_dtorBase)(p);
    return p;
}

AnimatedSprite *AnimatedSprite_deletingDtor(AnimatedSprite *p) {
    void *x;
    p->base.vtable = (void **)AnimatedSprite_vtable;
    x = p->cellAnim;
    if (x != NULL) {
        if (x != NULL) {
            CellAnim_dtor(x);
            _ZdlPv(x);
        }
        p->cellAnim = NULL;
    }
    ((void (*)(void *))Sprite_dtorBase)(p);
    _ZdlPv(p);
    return p;
}

void AnimatedSprite_DrawCell(u8 *p0) {
    NNS_G2dDrawCellAnimation((*(u32 *)((u8 *)p0 + 0x44) + 0x8));
}

void AnimatedSprite_LoadVram(void) {
    ((s32 (*)())Sprite_LoadVram)();
}

void AnimatedSprite_UnloadVram(void) {
    ((s32 (*)())Sprite_UnloadVram)();
}

void AnimatedSprite_Update(u8 *p0) {
    NNS_G2dTickCellAnimation((*(u32 *)((u8 *)p0 + 0x44) + 0x8));
}

void AnimatedSprite_SetAnimation(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = NNS_G2dGetAnimSequenceByIdx((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x44) + 0x4), ((u32)((s32)p1 << 0x10) >> 0x10));
    if (t0 != 0) {
        s32 t1 = (*(u32 *)((u8 *)p0 + 0x44) + 0x8);
        *(u32 *)((u8 *)p0 + 0x30) = p1;
        NNS_G2dSetCellAnimationSpeed((u8 *)t1, p2);
        ((s32 (*)())NNS_G2dSetCellAnimationSequence)((*(u32 *)((u8 *)p0 + 0x44) + 0x8), t0);
        NNS_G2dRestartCellAnimation((u8 *)(*(u32 *)((u8 *)p0 + 0x44) + 0x8));
    }
}

void AnimatedSprite_SetFrame(u8 *p0, s32 p1) {
    NNS_G2dSetCellAnimationSpeed((u8 *)(*(u32 *)((u8 *)p0 + 0x44) + 0x8), 0);
    ((s32 (*)())NNS_G2dSetCellAnimationCurrentFrame)((*(u32 *)((u8 *)p0 + 0x44) + 0x8), ((u32)((s32)p1 << 0x10) >> 0x10));
}

#pragma thumb reset

