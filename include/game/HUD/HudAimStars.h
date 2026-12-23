#ifndef GAME_HUD_HUDAIMSTARS_H
#define GAME_HUD_HUDAIMSTARS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudAimStars HudAimStars;
typedef struct Obj_0200a080_HudAimStars_ctor Obj_0200a080_HudAimStars_ctor;
typedef struct Sprite Sprite;
typedef struct UnkStruct_0200a308_HudAimStars_Show UnkStruct_0200a308_HudAimStars_Show;
typedef struct UnkStruct_0200a338_HudAimStars_Hide UnkStruct_0200a338_HudAimStars_Hide;

struct HudAimStars {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;  /* sprites are in VRAM; Draw does nothing when 0 */
    /* 008 */ s32 shownStars;  /* stars drawn now, moves by one per animation; -1 = first update not done */
    /* 00c */ fx32 x;  /* place of the first star (label x + 0x30 px) */
    /* 010 */ fx32 y;
    /* 014 */ Sprite *label;  /* HUD_LowerLabels1 cell 2 "AIM" */
    /* 018 */ Sprite *stars[10];  /* 14 px apart */
    /* 040 */ u32 animStar;  /* index of the star that pulses */
    /* 044 */ s32 animPhase;  /* 0..0x8000; scale = sin(phase) + 1 */
    /* 048 */ s32 animState;  /* HudStarAnim */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudAimStars_vtable[];

Obj_0200a080_HudAimStars_ctor *HudAimStars_ctor(Obj_0200a080_HudAimStars_ctor *o, s32 a1, const char *name2, s32 mode, s32 p4, s32 p5);
HudAimStars *HudAimStars_dtor(HudAimStars *s);
HudAimStars *HudAimStars_deletingDtor(HudAimStars *s);
void HudAimStars_Enter(u8 *p0);
void HudAimStars_Exit(u8 *p0);
void HudAimStars_unk_0200a1c8(void);
void HudAimStars_unk_0200a1cc(void);
void HudAimStars_Update(HudAimStars *o, u8 *p);
void HudAimStars_Draw(HudAimStars *s);
void HudAimStars_Show(UnkStruct_0200a308_HudAimStars_Show *s);
void HudAimStars_Hide(UnkStruct_0200a338_HudAimStars_Hide *s);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDAIMSTARS_H */
