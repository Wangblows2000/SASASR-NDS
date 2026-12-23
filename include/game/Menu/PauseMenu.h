#ifndef GAME_MENU_PAUSEMENU_H
#define GAME_MENU_PAUSEMENU_H

#include <nitro/types.h>
#include "base.h"

typedef struct Obj_02008648 Obj_02008648;
typedef struct Obj_02008cc4 Obj_02008cc4;
typedef struct PauseMenu PauseMenu;

typedef enum PauseOption {
    PAUSE_OPTION_RESUME = 0,
    PAUSE_OPTION_QUIT = 1,
    PAUSE_OPTION_RESTART = 2,
    PAUSE_OPTION_WFC_MENU = 3
} PauseOption;

typedef enum PauseExitState {
    PAUSE_EXIT_NONE = 0,
    PAUSE_EXIT_DISCONNECTING = 1,
    PAUSE_EXIT_WAIT_BUTTON = 2,
    PAUSE_EXIT_DONE = 3
} PauseExitState;

struct PauseMenu {
    /* 000 */ s32 panelState;  /* PopupState of the option panel */
    /* 004 */ s32 confirmState;  /* PopupState of the "are you sure" popup */
    /* 008 */ s32 connection;  /* NetManager_GetLinkType: 0 none, 1 wireless host, 2 wireless client, 3 WFC */
    /* 00c */ s32 exitState;  /* PauseExitState */
    /* 010 */ u8 isOpen;
    /* 011 */ u8 isClosing;
    /* 012 */ u8 pad_12[0x2];
    /* 014 */ s32 inputDelay;  /* 6 frames */
    /* 018 */ s32 selected;
    /* 01c */ u32 panelKey;  /* UI_PAUSE_PANEL_2 or _3 */
    /* 020 */ s32 optionCount;  /* 1..3 */
    /* 024 */ s32 options[3];  /* PauseOption. Update searches 4 entries, the fourth is +30 */
    /* 030 */ s32 unk_30;  /* first argument of Open (Race+790), not read here */
    /* 034 */ u8 keepAudio;  /* second argument of Open: 1 = do not pause the audio */
    /* 035 */ u8 pad_35[0x3];
    /* 038 */ u32 unk_38;  /* only cleared by the ctor */
};

struct Obj_02008cc4 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    s32 f14;
    s32 f18;
    u32 f1c;
    s32 f20;
    s32 f24[4];
};

struct Obj_02008648 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    s32 f14;
    s32 f18;
    u32 f1c;
    s32 f20;
    s32 f24[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 kPauseCursorPoses[];

PauseMenu *PauseMenu_ctor(PauseMenu *s);
s32 PauseMenu_dtor(s32 p0);
void PauseMenu_Open(PauseMenu *o, s32 a1, u8 a2);
void PauseMenu_Update(Obj_02008648 *o);
void GameMode_OnQuit(void);
void PauseMenu_SetFrontEndEntry(PauseMenu *o);
void PauseMenu_Close(Obj_02008cc4 *o, BOOL flag);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_PAUSEMENU_H */
