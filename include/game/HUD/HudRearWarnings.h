#ifndef GAME_HUD_HUDREARWARNINGS_H
#define GAME_HUD_HUDREARWARNINGS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudRearWarnings HudRearWarnings;
typedef struct HudWarning HudWarning;
typedef struct Racer_02009c78_HudRearWarnings_Update Racer_02009c78_HudRearWarnings_Update;

struct HudWarning {
    /* 000 */ fx32 distance;
    /* 004 */ fx32 side;
};

struct HudRearWarnings {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 racerCount;  /* no isShown in this class */
    /* 008 */ HudWarning racers[5];  /* racers up to 1f4 units behind, 96 units to the side */
    /* 030 */ u8 projectileCount;
    /* 031 */ u8 pad_31[0x3];
    /* 034 */ HudWarning projectiles[4];  /* up to 3e8 units behind */
};

#ifdef __cplusplus
extern "C" {
#endif

extern const u32 kProjectileWarningIcons[];
extern const u32 kRacerWarningIcons[];
extern u8 HudRearWarnings_vtable[];

HudRearWarnings *HudRearWarnings_ctor(HudRearWarnings *s);
void HudRearWarnings_ResetAndShow(HudRearWarnings *s);
void HudRearWarnings_Reset(HudRearWarnings *s);
void HudRearWarnings_Update(HudRearWarnings *o, Racer_02009c78_HudRearWarnings_Update *self);
void HudRearWarnings_Show(void);
void HudRearWarnings_Hide(void);
void HudRearWarnings_dtor(void);
s32 HudRearWarnings_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDREARWARNINGS_H */
