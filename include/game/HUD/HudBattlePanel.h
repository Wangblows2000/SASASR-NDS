#ifndef GAME_HUD_HUDBATTLEPANEL_H
#define GAME_HUD_HUDBATTLEPANEL_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudBattleHealth HudBattleHealth;
typedef struct HudBattlePanel HudBattlePanel;
typedef struct HudElement HudElement;
typedef struct HudTimeLimit HudTimeLimit;
typedef struct Sprite Sprite;
typedef struct UnkStruct_02009504_HudBattlePanel_Update UnkStruct_02009504_HudBattlePanel_Update;

struct HudBattlePanel {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;
    /* 008 */ u32 unk_8;  /* 0 */
    /* 00c */ u32 unk_c;
    /* 010 */ fx32 x;  /* argument + 6 px, not read later */
    /* 014 */ fx32 y;  /* argument + 1d px */
    /* 018 */ Sprite *unk_18;  /* always NULL, but shown and deleted when set */
    /* 01c */ HudElement *unk_1c;  /* always NULL */
    /* 020 */ HudBattleHealth *health;
    /* 024 */ HudTimeLimit *timeLimit;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudBattlePanel_vtable[];

HudBattlePanel *HudBattlePanel_ctor(HudBattlePanel *o, const char *a, const char *b, const char *c, const char *d, s32 e, s32 x, s32 y);
s32 HudBattlePanel_dtor(u8 *p0);
s32 HudBattlePanel_deletingDtor(u8 *p0);
void HudBattlePanel_Enter(u8 *p0);
void HudBattlePanel_Exit(u8 *p0);
void HudBattlePanel_unk_020094fc(void);
void HudBattlePanel_unk_02009500(void);
void HudBattlePanel_Update(UnkStruct_02009504_HudBattlePanel_Update *s, s32 a);
void HudBattlePanel_Draw(u8 *p0);
void HudBattlePanel_Show(u8 *p0);
void HudBattlePanel_Hide(u8 *p0);
void HudBattlePanel_OnMessage(u8 *p0, s32 p1);
void HudElement_unk_020095f0(void);
void HudElement_Exit(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDBATTLEPANEL_H */
