#ifndef GAME_HUD_HUDRACETIMER_H
#define GAME_HUD_HUDRACETIMER_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudRaceTimer HudRaceTimer;
typedef struct HudTimeDisplay HudTimeDisplay;
typedef struct Obj_0200c470_HudRaceTimer_ctor Obj_0200c470_HudRaceTimer_ctor;
typedef struct Sprite Sprite;

struct HudRaceTimer {
    /* 000 */ void *unk_0;
    /* 004 */ u8 pad_4[0x3];
    /* 007 */ u8 isShown;
    /* 008 */ s32 unk_08;  /* 0 */
    /* 00c */ s32 unk_0c;  /* 0 */
    /* 010 */ fx32 bestX;  /* place of the second display */
    /* 014 */ fx32 bestY;
    /* 018 */ Sprite *panel;  /* "HUD_Scorepanel_RaceTimer" */
    /* 01c */ HudTimeDisplay *currentLap;  /* source 0, Racer+a98 */
    /* 020 */ HudTimeDisplay *bestLap;  /* source 2, Racer+aa0 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudRaceTimer_vtable[];

Obj_0200c470_HudRaceTimer_ctor *HudRaceTimer_ctor(Obj_0200c470_HudRaceTimer_ctor *o, const char *name, s32 a2, const char *a3, s32 a4, s32 x, s32 y);
s32 HudRaceTimer_dtor(u8 *p0);
s32 HudRaceTimer_deletingDtor(u8 *p0);
void HudRaceTimer_Enter(u8 *p0);
void HudRaceTimer_Exit(u8 *p0);
void HudRaceTimer_unk_0200c5b8(void);
void HudRaceTimer_unk_0200c5bc(void);
void HudRaceTimer_Update(u8 *p0, s32 p1);
void HudRaceTimer_Draw(u8 *p0);
void HudRaceTimer_Show(u8 *p0);
void HudRaceTimer_Hide(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDRACETIMER_H */
