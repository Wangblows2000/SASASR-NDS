#ifndef GAME_HUD_HUDBATTLEHEALTH_H
#define GAME_HUD_HUDBATTLEHEALTH_H

#include <nitro/types.h>
#include "base.h"

typedef struct HudBattleHealth HudBattleHealth;
typedef struct Sprite Sprite;
typedef struct Str23_0200a368 Str23_0200a368;
typedef struct UnkObj_0200a6dc UnkObj_0200a6dc;
typedef struct UnkObj_0200a700 UnkObj_0200a700;

struct HudBattleHealth {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;  /* sprites are in VRAM; Draw does nothing when 0 */
    /* 008 */ Sprite *background[11];  /* HUD_Scorepanel_StarBattle: cell 0 top, 1 middle, 2 end; 16 px apart */
    /* 034 */ Sprite *healthCircles[6];  /* HUD_HealthCircle: cell = health - 1; NULL above the racer count */
    /* 04c */ Sprite *faces[6];  /* MapIcons/<character folder name>, else MapIcons/Sonic */
};

struct Str23_0200a368 { char c[0x17]; };

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudBattleHealth_vtable[];
extern char data_02103638[];
extern char data_0210365c[];
extern char data_02103678[];
extern char data_0210368c[];
extern Str23_0200a368 data_02103694;

HudBattleHealth *HudBattleHealth_ctor(HudBattleHealth *self);
s32 HudBattleHealth_dtor(u8 *p0);
s32 HudBattleHealth_deletingDtor(u8 *p0);
void HudBattleHealth_Enter(u8 *p0);
void HudBattleHealth_Exit(u8 *p0);
void HudBattleHealth_Update(HudBattleHealth *s);
void HudBattleHealth_Draw(u8 *p0);
void HudBattleHealth_Show(u8 *p0);
void HudBattleHealth_Hide(u8 *p0);
void HudBattleHealth_DeleteSprites(void *self, void **arr, s32 n);
void HudBattleHealth_DrawSprites(void *self, void **arr, s32 n);
void HudBattleHealth_ShowSprites(void *self, UnkObj_0200a6dc **arr, s32 n);
void HudBattleHealth_HideSprites(void *self, UnkObj_0200a700 **arr, s32 n);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDBATTLEHEALTH_H */
