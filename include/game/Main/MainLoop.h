#ifndef GAME_MAIN_MAINLOOP_H
#define GAME_MAIN_MAINLOOP_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct FrontEndParams FrontEndParams;
typedef struct MainLoop MainLoop;
typedef struct ScreenManager ScreenManager;
typedef struct Statics_020eaaf8 Statics_020eaaf8;

struct MainLoop {
    /* 000 */ u8 isDoubleUpdate;  /* this frame runs two updates and draws once */
    /* 001 */ u8 unk_01;
    /* 002 */ u8 changePending;  /* nextState is valid */
    /* 003 */ u8 pad_3[0x1];
    /* 004 */ s32 frontEndEntry;  /* gFrontEndEntryPoint: first front-end screen; 1,3,5,8 by result panel, 4 net, 6 mission, 10 other */
    /* 008 */ s32 slowFrames;  /* frames in a row over 15000 microseconds; 2 start the double update */
    /* 00c */ s32 state;  /* MainState */
    /* 010 */ s32 nextState;  /* MainState */
    /* 014 */ s32 frameCount;
    /* 018 */ s32 frontEndOption;  /* gFrontEndEntryOption: 0 offline, 1 wireless, 2 WFC */
};

struct Statics_020eaaf8 {
    fx32 pi, degToRad, full, two;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020eaaf8 sAngleConstants_MainLoop;
extern u32 sLastFrameTime;
extern u8 data_02104150[];
extern char data_02104154[];
extern char data_0210415c[];
extern char data_02104170[];
extern char data_02104180[];
extern char data_0210419c[];
extern char data_021041a8[];
extern u8 data_021041c0[];
extern MainLoop *gMainLoop;
extern u32 sLastUpdateTime;
extern u32 gFrameTimeUs;
extern ScreenManager *gScreenManager;
extern void *data_021151e8;
extern u32 gDebugMenu;
extern FrontEndParams *gFrontEndParams;
extern u8 pool[20];

void MainLoop_Boot(void);
void MainLoop_Run(void);
void MainLoop_RunFrame(void);
void MainLoop_CreateSystems(void *arg);
void MainLoop_DestroyRaceObjects(void);
void MainLoop_SetupFrontEndHeaps(void);
void MainLoop_SetupRaceHeaps(void);
void MainLoop_SetupBootHeaps(void);
void MainLoop_SetNextState(s32 p0);
void MainLoop_LeaveState(u32 mode);
void MainLoop_EnterState(s32 mode);
void AssetCacheEntry_ctor(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MAIN_MAINLOOP_H */
