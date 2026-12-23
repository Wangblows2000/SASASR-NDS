#ifndef GAME_MENU_SCREENMANAGER_H
#define GAME_MENU_SCREENMANAGER_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_connection.h"

typedef struct NameTable_0203b304 NameTable_0203b304;
typedef struct Screen Screen;
typedef struct ScreenManager ScreenManager;
typedef struct UnkStruct_0203b0ac UnkStruct_0203b0ac;
typedef struct UnkStruct_0203b0dc UnkStruct_0203b0dc;
typedef struct UnkStruct_0203b170_ScreenManager_ExitFrontEnd UnkStruct_0203b170_ScreenManager_ExitFrontEnd;

#define SCREEN_BOTH (SCREEN_MAIN | SCREEN_SUB)

struct ScreenManager {
    /* 000 */ Screen *screens[2];  /* only index 0 (FrontEndScreen) is used */
    /* 008 */ Screen *current;
    /* 00c */ u8 enterPending;
    /* 00d */ u8 pad_d[0x3];
    /* 010 */ s32 nextScreen;  /* 1 = none */
    /* 014 */ u8 language;  /* OS owner info: 1 English, 2 French, 3 German, 4 Italian, 5 Spanish */
    /* 015 */ u8 pad_15[0x3];
    /* 018 */ void *uiPackage;
    /* 01c */ u8 isActive;
    /* 01d */ u8 pad_1d[0x3];
    /* 020 */ s32 unk_20;
};

struct UnkStruct_0203b0dc {
    void *unk0;
    u8 unk4[0x18];
    u8 unk1c;
};

struct NameTable_0203b304 {
    const char *names[8];
};

struct UnkStruct_0203b0ac {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u8 unkC;
    u8 padD[3];
    s32 unk10;
    u8 language;
    u8 pad15[3];
    u32 unk18;
    u8 unk1c;
    u8 pad1d[3];
    u32 unk20;
};

#ifdef __cplusplus
extern "C" {
#endif

extern NameTable_0203b304 kLanguageSuffixes;
extern char data_02107ca8[];
extern char data_02107cd8[];
extern u8 sCommonText[];

UnkStruct_0203b0ac *ScreenManager_ctor(UnkStruct_0203b0ac *self);
void ScreenManager_EnterFrontEnd(UnkStruct_0203b0dc *self);
void ScreenManager_ExitFrontEnd(UnkStruct_0203b170_ScreenManager_ExitFrontEnd *self);
void ScreenManager_EnableUi(void);
void ScreenManager_DisableUi(void);
void ScreenManager_Update(u8 *p0);
void ScreenManager_Draw(u8 *p0, s32 p1);
void ScreenManager_SetScreen(ScreenManager *p, s32 i);
void ScreenManager_ExitScreen(u8 *p0);
void ScreenManager_LoadGlobalUi(ScreenManager *p);
void ScreenManager_DebugPrint(void);
void ScreenManager_DebugPrintColour(void);
u32 ScreenManager_GetLanguageSuffix(ScreenManager *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCREENMANAGER_H */
