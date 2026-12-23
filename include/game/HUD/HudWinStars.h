#ifndef GAME_HUD_HUDWINSTARS_H
#define GAME_HUD_HUDWINSTARS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Arg_0200c084 Arg_0200c084;
typedef struct HudWinStars HudWinStars;
typedef struct Sprite Sprite;
typedef struct UnkStruct_0200bd40 UnkStruct_0200bd40;
typedef struct Vec_0200be40 Vec_0200be40;
typedef struct WinStar WinStar;

struct WinStar {
    /* 000 */ s32 progress;  /* starts at 0x300, the star is done at 0x8000 */
    /* 004 */ s32 speed;
    /* 008 */ s32 spin;
    /* 00c */ fx32 startX;
    /* 010 */ fx32 startY;
    /* 014 */ fx32 targetX;  /* place of the star Racer+7e0 on the panel, with a random offset */
    /* 018 */ fx32 sway;  /* sideways size of the path */
    /* 01c */ s32 arcHeight;
    /* 020 */ Sprite *sprite;
};

struct HudWinStars {
    /* 000 */ void *unk_0;
    /* 004 */ u8 pad_4[0x3];
    /* 007 */ u8 isShown;  /* first member after the HudElement base (0..6) */
    /* 008 */ WinStar stars[16];
    /* 248 */ WinStar *active[16];
    /* 288 */ s32 activeCount;
    /* 28c */ s32 cooldown;
    /* 290 */ s32 requested;  /* HudWinStars_RequestStars, stars to start this frame */
    /* 294 */ s32 streamFrames;  /* HudWinStars_StartStream; a new group starts every second frame */
    /* 298 */ s32 streamStars;  /* stars per group */
    /* 29c */ s32 bigBurst;  /* HudWinStars_StartBigBurst: double scale, cell 1 */
};

struct Arg_0200c084 {
    u8 pad0[4];
    u8 f4[0x7e0 - 4];
    s32 f7e0;
};

struct Vec_0200be40 {
    s32 x, y, z;
};

struct UnkStruct_0200bd40 {
    void *vt;
    u8 pad4[3];
    u8 f7;
    WinStar entries[16];
    WinStar *ptrs[16];
    s32 f288[6];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudWinStars_vtable[];

UnkStruct_0200bd40 *HudWinStars_ctor(UnkStruct_0200bd40 *o, const char *name);
HudWinStars *HudWinStars_dtor(HudWinStars *p);
HudWinStars *HudWinStars_deletingDtor(HudWinStars *p);
void HudWinStars_Enter(u8 *p0);
void HudWinStars_Exit(u8 *p0);
s32 HudWinStars_WorldToScreen(const Vec_0200be40 *p, s32 *ox, s32 *oy);
void HudWinStars_Update(HudWinStars *o, Arg_0200c084 *a);
void HudWinStars_Draw(HudWinStars *o);
void HudWinStars_Show(HudWinStars *p);
void HudWinStars_Hide(HudWinStars *p);
void HudWinStars_RequestStars(u8 *p, s32 v);
void HudWinStars_StartStream(s32 p0, s32 p1, s32 p2);
void HudWinStars_StartBigBurst(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDWINSTARS_H */
