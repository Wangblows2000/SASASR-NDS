#ifndef GAME_MENU_FRONTENDSCREEN_H
#define GAME_MENU_FRONTENDSCREEN_H

#include <nitro/types.h>
#include "base.h"

typedef struct FrontEndScene FrontEndScene;
typedef struct FrontEndScreen FrontEndScreen;

struct FrontEndScreen {
    /* 000 */ void *vtable;
    /* 004 */ u32 unk_4;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 FrontEndScreen_vtable[];
extern u8 data_02108404[];
extern u8 data_02108424[];
extern u8 data_02108430[];
extern FrontEndScene *gFrontEndScene;

s32 FrontEndScreen_ctor(u8 *p0);
s32 FrontEndScreen_dtor(s32 p0);
s32 FrontEndScreen_deletingDtor(s32 p0);
void FrontEndScreen_Enter(void);
void FrontEndScreen_Update(void);
void FrontEndScreen_Draw(void);
void FrontEndScreen_Exit(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_FRONTENDSCREEN_H */
