#ifndef GAME_HUD_HUDPOSITIONCOUNTER_H
#define GAME_HUD_HUDPOSITIONCOUNTER_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudPositionCounter HudPositionCounter;
typedef struct Obj_0200ae04_HudPositionCounter_ctor Obj_0200ae04_HudPositionCounter_ctor;
typedef struct Sprite Sprite;
typedef struct UnkStruct_0200af28 UnkStruct_0200af28;
typedef struct UnkStruct_0200af58 UnkStruct_0200af58;
typedef struct UnkStruct_0200afb0_Arg UnkStruct_0200afb0_Arg;
typedef struct UnkStruct_0200afb0_HudPositionCounter_Update UnkStruct_0200afb0_HudPositionCounter_Update;
typedef struct UnkStruct_0200b070 UnkStruct_0200b070;
typedef struct UnkStruct_0200b098_HudPositionCounter_Show UnkStruct_0200b098_HudPositionCounter_Show;
typedef struct UnkStruct_0200b0c8_HudPositionCounter_Hide UnkStruct_0200b0c8_HudPositionCounter_Hide;

struct HudPositionCounter {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;  /* sprites are in VRAM; Draw does nothing when 0 */
    /* 008 */ u32 position;  /* Racer+b58, at most racerCount and 6 */
    /* 00c */ u32 racerCount;
    /* 010 */ u32 lastRacerCount;  /* last count of not eliminated racers, kept after the local racer has finished */
    /* 014 */ fx32 totalX;  /* written by the constructor, never read here */
    /* 018 */ fx32 y;
    /* 01c */ fx32 positionX;
    /* 020 */ fx32 slashX;
    /* 024 */ Sprite *label;  /* txt_TOP_RACE_hud cell 1 "POS" */
    /* 028 */ Sprite *positionDigit;  /* 28..30 is also walked as an array of 3 */
    /* 02c */ Sprite *slash;
    /* 030 */ Sprite *totalDigit;
};

struct UnkStruct_0200b070 {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x24 - 8];
    void *f24;
    void *objs[3];
};

struct UnkStruct_0200afb0_Arg {
    u8 unk0[0xacc];
    u8 unkACC;
    u8 unkACD[0x8b];
    u32 unkB58;
};

struct UnkStruct_0200af58 {
    void *vt;
    u8 pad4[0x24 - 4];
    void *f24;
    void *objs[3];
};

struct UnkStruct_0200af28 {
    void *vt;
    u8 pad4[0x24 - 4];
    void *f24;
    void *objs[3];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kPositionCounterGlyphWidths[];
extern u8 HudPositionCounter_vtable[];

Obj_0200ae04_HudPositionCounter_ctor *HudPositionCounter_ctor(Obj_0200ae04_HudPositionCounter_ctor *o, s32 a1, const char *n2, const char *n3, s32 mode, s32 x, s32 y);
UnkStruct_0200af28 *HudPositionCounter_dtor(UnkStruct_0200af28 *s);
UnkStruct_0200af58 *HudPositionCounter_deletingDtor(UnkStruct_0200af58 *s);
void HudPositionCounter_Enter(u8 *p0);
void HudPositionCounter_Exit(u8 *p0);
void HudPositionCounter_unk_0200afa8(void);
void HudPositionCounter_unk_0200afac(void);
void HudPositionCounter_Update(UnkStruct_0200afb0_HudPositionCounter_Update *s, UnkStruct_0200afb0_Arg *p);
void HudPositionCounter_Draw(UnkStruct_0200b070 *s);
void HudPositionCounter_Show(UnkStruct_0200b098_HudPositionCounter_Show *s);
void HudPositionCounter_Hide(UnkStruct_0200b0c8_HudPositionCounter_Hide *s);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDPOSITIONCOUNTER_H */
