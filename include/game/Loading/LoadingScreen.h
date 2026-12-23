#ifndef GAME_LOADING_LOADINGSCREEN_H
#define GAME_LOADING_LOADINGSCREEN_H

#include <nitro/types.h>
#include "base.h"
#include "game/Network/NetController.h"

typedef struct AudioManager AudioManager;
typedef struct LoadingScreen LoadingScreen;
typedef struct PathLink PathLink;
typedef struct RenderList RenderList;
typedef struct SignalStrengthIcon SignalStrengthIcon;
typedef struct Sprite Sprite;

struct LoadingScreen {
    /* 000 */ u8 isMultibootChild;
    /* 001 */ u8 isActive;
    /* 002 */ u8 pad_2[0x2];
    /* 004 */ void *background;
    /* 008 */ u32 lastSoundFrame;  /* VBlank counter of the last sound update */
    /* 00c */ u32 startFrame;
    /* 010 */ Sprite *textSprite;
};

#ifdef __cplusplus
extern "C" {
#endif

extern const char *kLoadingTextSprites[];
extern const PathLink kLoadingSpritePositions[];
extern char data_02104698[];
extern char data_021046a8[];
extern char data_021046c0[];
extern char data_021046d4[];
extern SignalStrengthIcon *gSignalStrengthIcon;
extern LoadingScreen sLoadingScreen;
extern u8 sLoadingThread[];
extern AudioManager *gAudioManager;
extern RenderList *gRenderList;

void LoadingScreen_ThreadMain(void);
void LoadingScreen_Start(void);
void LoadingScreen_Stop(void);
void LoadingScreen_Draw(void);
void LoadingScreen_CheckLid(void);
s32 LoadingScreen_IsActive(void);
void LoadingScreen_UpdateSound(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LOADING_LOADINGSCREEN_H */
