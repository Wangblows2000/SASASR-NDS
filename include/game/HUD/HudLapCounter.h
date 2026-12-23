#ifndef GAME_HUD_HUDLAPCOUNTER_H
#define GAME_HUD_HUDLAPCOUNTER_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudLapCounter HudLapCounter;
typedef struct Obj_0200aaf4_HudLapCounter_ctor Obj_0200aaf4_HudLapCounter_ctor;
typedef struct Sprite Sprite;
typedef struct UnkStruct_0200ac34 UnkStruct_0200ac34;
typedef struct UnkStruct_0200ac64 UnkStruct_0200ac64;
typedef struct UnkStruct_0200acbc_HudLapCounter_Update UnkStruct_0200acbc_HudLapCounter_Update;
typedef struct UnkStruct_0200ad38 UnkStruct_0200ad38;
typedef struct UnkStruct_0200ad60 UnkStruct_0200ad60;
typedef struct UnkStruct_0200ada4_HudLapCounter_Show UnkStruct_0200ada4_HudLapCounter_Show;
typedef struct UnkStruct_0200add4_HudLapCounter_Hide UnkStruct_0200add4_HudLapCounter_Hide;

struct HudLapCounter {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 hasPositionCounter;  /* constructor argument; when 0 the lap digit is drawn 10 px higher */
    /* 008 */ u8 isShown;
    /* 009 */ u8 pad_9[3];
    /* 00c */ u32 lap;  /* Racer+ac0 + 1, at most lapCount and 6 */
    /* 010 */ u32 lapCount;  /* GameData+b10; 0 = no lap limit, slash and total hidden */
    /* 014 */ fx32 lapX;
    /* 018 */ fx32 unk_18;  /* same value as slashX, written by the constructor, never read */
    /* 01c */ fx32 slashX;
    /* 020 */ fx32 y;
    /* 024 */ Sprite *label;  /* txt_TOP_RACE_hud cell 0 "LAP" */
    /* 028 */ Sprite *lapDigit;  /* HUD_Upper_LargeNum; the code also walks 28..30 as an array of 3 */
    /* 02c */ Sprite *slash;  /* HUD_Upper_smallnum cell 10 */
    /* 030 */ Sprite *totalDigit;
};

struct UnkStruct_0200ad38 {
    u8 pad[8];
    u8 f8;
    u8 pad9[0x24 - 9];
    void *f24;
    void *objs[3];
};

struct UnkStruct_0200ad60 {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x14 - 8];
    s32 f14;
    u32 pad18;
    s32 f1c;
    s32 f20;
    u32 pad24;
    Sprite *objs[3];
};

struct UnkStruct_0200ac64 {
    void *vt;
    u8 pad4[0x24 - 4];
    void *f24;
    void *objs[3];
};

struct UnkStruct_0200ac34 {
    void *vt;
    u8 pad4[0x24 - 4];
    void *f24;
    void *objs[3];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kLapCounterGlyphWidths[];
extern u8 HudLapCounter_vtable[];

Obj_0200aaf4_HudLapCounter_ctor *HudLapCounter_ctor(Obj_0200aaf4_HudLapCounter_ctor *o, s32 a1, const char *n2, const char *n3, s32 mode, s32 x, s32 y, u8 flag);
UnkStruct_0200ac34 *HudLapCounter_dtor(UnkStruct_0200ac34 *s);
UnkStruct_0200ac64 *HudLapCounter_deletingDtor(UnkStruct_0200ac64 *s);
void HudLapCounter_Enter(u8 *p0);
void HudLapCounter_Exit(u8 *p0);
void HudLapCounter_unk_0200acb4(void);
void HudLapCounter_unk_0200acb8(void);
void HudLapCounter_Update(UnkStruct_0200acbc_HudLapCounter_Update *s, u8 *p);
void HudLapCounter_Draw(UnkStruct_0200ad38 *s);
void HudLapCounter_LayoutDigits(UnkStruct_0200ad60 *s);
void HudLapCounter_Show(UnkStruct_0200ada4_HudLapCounter_Show *s);
void HudLapCounter_Hide(UnkStruct_0200add4_HudLapCounter_Hide *s);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDLAPCOUNTER_H */
