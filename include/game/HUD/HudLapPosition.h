#ifndef GAME_HUD_HUDLAPPOSITION_H
#define GAME_HUD_HUDLAPPOSITION_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudLapCounter HudLapCounter;
typedef struct HudLapPosition HudLapPosition;
typedef struct HudLapPositionFlags HudLapPositionFlags;
typedef struct HudPositionCounter HudPositionCounter;
typedef struct Obj_020098f0_HudLapPosition_ctor Obj_020098f0_HudLapPosition_ctor;
typedef struct Sprite Sprite;

struct HudLapPosition {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;
    /* 008 */ u32 unk_8;  /* 0 */
    /* 00c */ u32 unk_c;
    /* 010 */ fx32 x;
    /* 014 */ fx32 y;  /* 6 px lower when connected, 10h px lower when both counters exist */
    /* 018 */ Sprite *separator;  /* txt_TOP_RACE_hud cell 2 (a line), only with both flags */
    /* 01c */ HudPositionCounter *position;  /* NULL when not wanted */
    /* 020 */ HudLapCounter *lap;  /* NULL when not wanted */
};

struct HudLapPositionFlags {
    /* 000 */ u8 showPosition;
    /* 001 */ u8 showLap;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudLapPosition_vtable[];

Obj_020098f0_HudLapPosition_ctor *HudLapPosition_ctor(Obj_020098f0_HudLapPosition_ctor *o, s32 a1, s32 a2, s32 a3, s32 p4, s32 p5, s32 p6, u8 *p7);
s32 HudLapPosition_dtor(u8 *p0);
s32 HudLapPosition_deletingDtor(u8 *p0);
void HudLapPosition_Enter(u8 *p0);
void HudLapPosition_Exit(u8 *p0);
void HudLapPosition_unk_02009a6c(void);
void HudLapPosition_unk_02009a70(void);
void HudLapPosition_Update(u8 *p0, s32 p1);
void HudLapPosition_Draw(u8 *p0);
void HudLapPosition_Show(u8 *p0);
void HudLapPosition_Hide(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDLAPPOSITION_H */
