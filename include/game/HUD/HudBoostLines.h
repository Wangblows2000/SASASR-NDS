#ifndef GAME_HUD_HUDBOOSTLINES_H
#define GAME_HUD_HUDBOOSTLINES_H

#include <nitro/types.h>
#include "base.h"
#include "game/HUD/HudRainbow.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudBoostLines HudBoostLines;
typedef struct HudPos HudPos;
typedef struct Obj_0200a83c_HudBoostLines_Update Obj_0200a83c_HudBoostLines_Update;
typedef struct Sprite Sprite;
typedef struct UnkStruct_0200a934_HudBoostLines_Show UnkStruct_0200a934_HudBoostLines_Show;
typedef struct UnkStruct_0200a95c_HudBoostLines_Hide UnkStruct_0200a95c_HudBoostLines_Hide;

struct HudBoostLines {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;  /* sprites are in VRAM; Draw does nothing when 0 */
    /* 008 */ u8 isActive;
    /* 009 */ u8 pad_9[3];
    /* 00c */ HudPos pos[4];  /* bottom, right, top, left edge of the screen */
    /* 02c */ Sprite *lines[4];  /* HUD_BoostLine */
    /* 03c */ fx32 opacity;  /* 0..maxOpacity, >> 12 gives EVA of the blend unit, EVB = 16 - EVA */
    /* 040 */ fx32 maxOpacity;  /* 0xc000; 0x6000 on track themes 4, 6 and 10 (CP, HOTD, HOTDA) */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudBoostLines_vtable[];

HudBoostLines *HudBoostLines_ctor(HudBoostLines *s, s32 a1);
HudBoostLines *HudBoostLines_dtor(HudBoostLines *s);
HudBoostLines *HudBoostLines_deletingDtor(HudBoostLines *s);
void HudBoostLines_Enter(u8 *p0);
void HudBoostLines_Exit(u8 *p0);
void HudBoostLines_unk_0200a834(void);
void HudBoostLines_unk_0200a838(void);
void HudBoostLines_Update(Obj_0200a83c_HudBoostLines_Update *o, u8 *p);
void HudBoostLines_Draw(HudBoostLines *s);
void HudBoostLines_Show(UnkStruct_0200a934_HudBoostLines_Show *s);
void HudBoostLines_Hide(UnkStruct_0200a95c_HudBoostLines_Hide *s);
void HudBoostLines_Randomize(HudBoostLines *o);
void HudBoostLines_ApplyBlend(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDBOOSTLINES_H */
