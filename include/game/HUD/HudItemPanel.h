#ifndef GAME_HUD_HUDITEMPANEL_H
#define GAME_HUD_HUDITEMPANEL_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudItemPanel HudItemPanel;
typedef struct Obj_0200b500_HudItemPanel_Update Obj_0200b500_HudItemPanel_Update;
typedef struct Self_0200b670_HudItemPanel_LoadIcons Self_0200b670_HudItemPanel_LoadIcons;
typedef struct Sprite Sprite;
typedef struct UnkObj_0200b410 UnkObj_0200b410;
typedef struct UnkStruct_0200b410 UnkStruct_0200b410;

struct HudItemPanel {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;  /* sprites are in VRAM; Draw does nothing when 0 */
    /* 008 */ s32 item;  /* PickupKind shown now */
    /* 00c */ fx32 x;  /* both 0 at the only call */
    /* 010 */ fx32 y;
    /* 014 */ Sprite *multiplier;  /* HUD_ItemMultipler: cell 0 empty, 1 x2, 2 x3 */
    /* 018 */ Sprite *icons[20];  /* by PickupKind; NULL at 0, 16 and 17 */
};

struct UnkObj_0200b410 {
    void (**vt)();
    u8 pad4[0xc];
    s32 a;
    s32 b;
    u8 pad18[0xc];
    u32 f24;
};

struct UnkStruct_0200b410 {
    void *vt;
    u8 pad4[3];
    u8 f7;
    u32 f8;
    s32 a;
    s32 b;
    UnkObj_0200b410 *obj;
    void *items[20];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudItemPanel_vtable[];
extern char data_021037d0[];
extern char data_021037ec[];
extern char data_02103800[];
extern char data_02103818[];
extern char data_02103830[];
extern char data_0210384c[];
extern char data_02103868[];
extern char data_0210387c[];
extern char data_02103894[];
extern char data_021038ac[];
extern char data_021038c4[];
extern char data_021038dc[];
extern char data_021038f4[];

UnkStruct_0200b410 *HudItemPanel_ctor(UnkStruct_0200b410 *p, s32 a, s32 b);
HudItemPanel *HudItemPanel_dtor(HudItemPanel *p);
HudItemPanel *HudItemPanel_deletingDtor(HudItemPanel *p);
void HudItemPanel_Enter(u8 *p0);
void HudItemPanel_Exit(u8 *p0);
void HudItemPanel_unk_0200b4f8(void);
void HudItemPanel_unk_0200b4fc(void);
void HudItemPanel_Update(Obj_0200b500_HudItemPanel_Update *o, u8 *p);
void HudItemPanel_Draw(u8 *p0);
void HudItemPanel_Show(u8 *p0);
void HudItemPanel_Hide(u8 *p0);
void HudItemPanel_LoadIcons(Self_0200b670_HudItemPanel_LoadIcons *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDITEMPANEL_H */
