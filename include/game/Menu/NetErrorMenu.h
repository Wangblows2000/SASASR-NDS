#ifndef GAME_MENU_NETERRORMENU_H
#define GAME_MENU_NETERRORMENU_H

#include <nitro/types.h>
#include "base.h"
#include "game/HUD/Hud.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct NetErrorMenu NetErrorMenu;
typedef struct Statics_020ea734 Statics_020ea734;
typedef struct UiTextSource UiTextSource;
typedef struct UnkStruct_02008e40_NetErrorMenu_ctor UnkStruct_02008e40_NetErrorMenu_ctor;

typedef enum NetErrorMenuState {
    NET_ERROR_HIDDEN = 0,
    NET_ERROR_OPENING = 1,
    NET_ERROR_ACTIVE = 2,
    NET_ERROR_DISCONNECTING = 3,
    NET_ERROR_DISCONNECTED = 4,
    NET_ERROR_CLOSING = 5
} NetErrorMenuState;

struct NetErrorMenu {
    /* 000 */ s32 state;
    /* 004 */ u8 isExiting;  /* fade out has started */
    /* 005 */ u8 isOpen;
    /* 006 */ u8 isFatal;  /* error class 7 (NetStatus_GetErrorType): no button, the user must switch off */
    /* 007 */ u8 pad_7[0x1];
    /* 008 */ s32 inputDelay;  /* 6 when fatal, else 78h; the button icon appears at 0; 10 after disconnecting */
    /* 00c */ s32 connection;  /* NetManager_GetLinkType */
    /* 010 */ u8 isDisconnectSent;
    /* 011 */ u8 pad_11[0x3];
    /* 014 */ UiTextSource titleSource;
    /* 01c */ char title [0x20];  /* "%s %05d" with the error code */
    /* 03c */ s32 frontEndEntry;  /* for gFrontEndEntryPoint: 4 or 10 */
    /* 040 */ s32 frontEndOption;  /* for gFrontEndEntryOption: 0 offline, 1 wireless, 2 WFC */
};

struct Statics_020ea734 {
    fx32 full, pi, degToRad, two;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ea734 sAngleConstants_NetErrorMenu;
extern char data_021034a8[];
extern char data_021034b0[];
extern s32 gFrontEndEntryPoint;
extern s32 gFrontEndEntryOption;

UnkStruct_02008e40_NetErrorMenu_ctor *NetErrorMenu_ctor(UnkStruct_02008e40_NetErrorMenu_ctor *s);
s32 NetErrorMenu_dtor(s32 p0);
void NetErrorMenu_Open(NetErrorMenu *o);
void NetErrorMenu_Update(NetErrorMenu *o);
void NetErrorMenu_ShowPopup(NetErrorMenu *o);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_NETERRORMENU_H */
