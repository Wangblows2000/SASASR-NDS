#ifndef GAME_HUD_HUDELIMINATORPANEL_H
#define GAME_HUD_HUDELIMINATORPANEL_H

#include <nitro/types.h>
#include "base.h"

typedef struct HudEliminatorPanel HudEliminatorPanel;
typedef struct HudTimeLimit HudTimeLimit;

typedef enum HudElementType {
    HUD_ELEMENT_TIME_LIMIT = 0,
    HUD_ELEMENT_LAP_POSITION = 1,
    HUD_ELEMENT_RACE_TIMER = 2,
    HUD_ELEMENT_BATTLE = 3,
    HUD_ELEMENT_MISSION = 4,
    HUD_ELEMENT_ELIMINATOR = 5,
    HUD_ELEMENT_ITEM = 7,
    HUD_ELEMENT_MINIMAP = 8,
    HUD_ELEMENT_REAR_WARNINGS = 9,
    HUD_ELEMENT_RAINBOW = 10,
    HUD_ELEMENT_WIN_STARS = 11,
    HUD_ELEMENT_BOOST_LINES = 12
} HudElementType;

struct HudEliminatorPanel {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;
    /* 008 */ u32 unk_8[4];
    /* 018 */ HudTimeLimit *timeLimit;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudEliminatorPanel_vtable[];

s32 HudEliminatorPanel_ctor(u8 *p0);
s32 HudEliminatorPanel_dtor(u8 *p0);
s32 HudEliminatorPanel_deletingDtor(u8 *p0);
void HudEliminatorPanel_Enter(u8 *p0);
void HudEliminatorPanel_Exit(u8 *p0);
void HudEliminatorPanel_unk_02009678(void);
void HudEliminatorPanel_unk_0200967c(void);
void HudEliminatorPanel_Update(u8 *p0, s32 p1);
void HudEliminatorPanel_Draw(u8 *p0);
void HudEliminatorPanel_Show(u8 *p0);
void HudEliminatorPanel_Hide(u8 *p0);
void HudEliminatorPanel_OnMessage(u8 *p0, s32 p1);
void Sprite_SetFrame(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDELIMINATORPANEL_H */
