#ifndef GAME_HUD_HUDMISSIONPANEL_H
#define GAME_HUD_HUDMISSIONPANEL_H

#include <nitro/types.h>
#include "base.h"

typedef struct HudAimStars HudAimStars;
typedef struct HudMissionPanel HudMissionPanel;
typedef struct HudTimeLimit HudTimeLimit;
typedef struct Sprite Sprite;
typedef struct UnkStruct_020096ec_HudMissionPanel_ctor UnkStruct_020096ec_HudMissionPanel_ctor;

struct HudMissionPanel {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;
    /* 008 */ u32 unk_8;  /* 0 */
    /* 00c */ u32 unk_c;
    /* 010 */ Sprite *panel;  /* HUD_Scorepanel_MissionAvoid */
    /* 014 */ HudTimeLimit *timeLimit;
    /* 018 */ HudAimStars *aimStars;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudMissionPanel_vtable[];
extern u8 data_02103550[];

UnkStruct_020096ec_HudMissionPanel_ctor *HudMissionPanel_ctor(UnkStruct_020096ec_HudMissionPanel_ctor *s, s32 a1, s32 a2, s32 a3, s32 x, s32 y);
s32 HudMissionPanel_dtor(u8 *p0);
s32 HudMissionPanel_deletingDtor(u8 *p0);
void HudMissionPanel_Enter(u8 *p0);
void HudMissionPanel_Exit(u8 *p0);
void HudMissionPanel_unk_02009808(void);
void HudMissionPanel_unk_0200980c(void);
void HudMissionPanel_Update(u8 *p0, s32 p1);
void HudMissionPanel_Draw(u8 *p0);
void HudMissionPanel_Show(u8 *p0);
void HudMissionPanel_Hide(u8 *p0);
void HudMissionPanel_OnMessage(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDMISSIONPANEL_H */
