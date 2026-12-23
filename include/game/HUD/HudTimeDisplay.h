#ifndef GAME_HUD_HUDTIMEDISPLAY_H
#define GAME_HUD_HUDTIMEDISPLAY_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudTimeDisplay HudTimeDisplay;
typedef struct Obj_0200b87c_HudTimeDisplay_ctor Obj_0200b87c_HudTimeDisplay_ctor;
typedef struct Obj_0200b9d0_HudTimeDisplay_Update Obj_0200b9d0_HudTimeDisplay_Update;
typedef struct Sprite Sprite;
typedef struct UnkObj_0200baf8 UnkObj_0200baf8;
typedef struct UnkObj_0200bb28 UnkObj_0200bb28;
typedef struct UnkStruct_0200baf8 UnkStruct_0200baf8;
typedef struct UnkStruct_0200bb28 UnkStruct_0200bb28;

struct HudTimeDisplay {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;  /* sprites are in VRAM; Draw does nothing when 0 */
    /* 008 */ s32 source;  /* HudTimeSource */
    /* 00c */ u32 shownTime;  /* frames; 0x0fffffff = nothing drawn yet */
    /* 010 */ fx32 digitsX;
    /* 014 */ fx32 digitsY;
    /* 018 */ Sprite *label;  /* HUD_LowerLabels1: cell 0 "TIME", 1 "BEST" */
    /* 01c */ Sprite *digits[8];  /* m:ss:mmm */
};

struct UnkObj_0200bb28 {
    void (**vt)(struct UnkObj_0200bb28 *);
};

struct UnkStruct_0200bb28 {
    u8 pad0[7];
    u8 active;
    u8 pad8[0x10];
    UnkObj_0200bb28 *obj;
    UnkObj_0200bb28 *items[8];
};

struct UnkObj_0200baf8 {
    void (**vt)(struct UnkObj_0200baf8 *);
};

struct UnkStruct_0200baf8 {
    u8 pad0[7];
    u8 active;
    u8 pad8[0x10];
    UnkObj_0200baf8 *obj;
    UnkObj_0200baf8 *items[8];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kTimeDisplayGlyphWidths[];
extern u8 HudTimeDisplay_vtable[];
extern char data_02103954[];

Obj_0200b87c_HudTimeDisplay_ctor *HudTimeDisplay_ctor(Obj_0200b87c_HudTimeDisplay_ctor *o, s32 a1, const char *n2, s32 mode, s32 a4, s32 x, s32 y);
HudTimeDisplay *HudTimeDisplay_dtor(HudTimeDisplay *p);
HudTimeDisplay *HudTimeDisplay_deletingDtor(HudTimeDisplay *p);
void HudTimeDisplay_Enter(u8 *p0);
void HudTimeDisplay_Exit(u8 *p0);
void HudTimeDisplay_unk_0200b9c8(void);
void HudTimeDisplay_unk_0200b9cc(void);
void HudTimeDisplay_Update(Obj_0200b9d0_HudTimeDisplay_Update *o, u8 *p);
void HudTimeDisplay_Draw(HudTimeDisplay *p);
void HudTimeDisplay_Show(UnkStruct_0200baf8 *p);
void HudTimeDisplay_Hide(UnkStruct_0200bb28 *p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDTIMEDISPLAY_H */
