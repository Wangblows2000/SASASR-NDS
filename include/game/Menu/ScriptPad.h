#ifndef GAME_MENU_SCRIPTPAD_H
#define GAME_MENU_SCRIPTPAD_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_w15arg UnkStruct_w15arg;

struct UnkStruct_w15arg {
    u8 pad0[0xc];
    s32 *val;      /* 0x0c */
    s32 mode;      /* 0x10 */
    u8 f14[4];     /* 0x14: object passed to ScriptVariant_SetInt */
};

#ifdef __cplusplus
extern "C" {
#endif

void Script_IsStartPressed(s32 p0, UnkStruct_w15arg *p1);
void Script_IsSelectPressed(s32 p0, UnkStruct_w15arg *p1);
void Script_IsXPressed(s32 p0, UnkStruct_w15arg *p1);
void Script_IsYPressed(s32 p0, UnkStruct_w15arg *p1);
void Script_IsAPressed(s32 p0, UnkStruct_w15arg *p1);
void Script_IsBPressed(s32 p0, UnkStruct_w15arg *p1);
void Script_IsRPressed(s32 p0, UnkStruct_w15arg *p1);
void Script_IsLPressed(s32 p0, UnkStruct_w15arg *p1);
void Script_IsStartHeld(s32 p0, UnkStruct_w15arg *p1);
void Script_IsSelectHeld(s32 p0, UnkStruct_w15arg *p1);
void Script_IsXHeld(s32 p0, UnkStruct_w15arg *p1);
void Script_IsYHeld(s32 p0, UnkStruct_w15arg *p1);
void Script_IsAHeld(s32 p0, UnkStruct_w15arg *p1);
void Script_IsBHeld(s32 p0, UnkStruct_w15arg *p1);
void Script_IsRHeld(s32 p0, UnkStruct_w15arg *p1);
void Script_IsLHeld(s32 p0, UnkStruct_w15arg *p1);
void Script_IsUpRepeated(s32 p0, UnkStruct_w15arg *p1);
void Script_IsDownRepeated(s32 p0, UnkStruct_w15arg *p1);
void Script_IsLeftRepeated(s32 p0, UnkStruct_w15arg *p1);
void Script_IsRightRepeated(s32 p0, UnkStruct_w15arg *p1);
void Script_IsStartPressedKeyboard(s32 p0, UnkStruct_w15arg *p1);
void Script_IsConfirmPressed(s32 p0, UnkStruct_w15arg *p1);
void Script_IsBackPressed(s32 p0, UnkStruct_w15arg *p1);
void Script_IsTouching(s32 p0, UnkStruct_w15arg *p1);
void Script_IsJustTouched(s32 p0, UnkStruct_w15arg *p1);
void Script_GetTouchX(s32 p0, UnkStruct_w15arg *p1);
void Script_GetTouchY(s32 p0, UnkStruct_w15arg *p1);
void Script_IsRumblePakPresent(s32 p0, s32 p1);
void Script_PlayRumbleTest(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTPAD_H */
