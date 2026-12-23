#ifndef GAME_MENU_SCRIPTMISC_H
#define GAME_MENU_SCRIPTMISC_H

#include <nitro/types.h>
#include "base.h"

typedef struct MATHRandContext16 MATHRandContext16;
typedef struct UnkStruct_w15arg UnkStruct_w15arg;

struct MATHRandContext16 {
    /* 000 */ u32 x;
    /* 004 */ u32 mul;  /* 5d588b65 */
    /* 008 */ u32 add;  /* 269ec3 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_02108860[];
extern u8 data_0210886c[];
extern u8 data_02108874[];
extern u8 data_02108880[];
extern u8 sScriptRandom[];

void Script_SeedRandom(s32 p0, u8 *p1);
void Script_GetRandom(s32 p0, UnkStruct_w15arg *p1);
void Script_GetVBlankCount(s32 p0, s32 p1);
void Script_PlaceAfterText(s32 p0, UnkStruct_w15arg *p1);
void UiObject_MarkDirty(s32 p0);
void Script_PlaceBeforeText(s32 p0, UnkStruct_w15arg *p1);
void Script_IsPreviewBuild(s32 p0, s32 p1);
void Script_GetBuildString(s32 p0, u8 *p1);
void Script_ResetSystem(void);
void Script_unk_02053acc(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTMISC_H */
