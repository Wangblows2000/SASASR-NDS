#ifndef GAME_MENU_SCRIPTAUDIO_H
#define GAME_MENU_SCRIPTAUDIO_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct ScriptAsset ScriptAsset;
typedef struct Statics_020ebd30 Statics_020ebd30;
typedef struct UnkArgs_0204bb30 UnkArgs_0204bb30;
typedef struct UnkMsg_0204bb30 UnkMsg_0204bb30;

typedef enum ScriptAssetState {
    SCRIPT_ASSET_NONE = 0,
    SCRIPT_ASSET_LOADING = 1,
    SCRIPT_ASSET_LOADED = 2
} ScriptAssetState;

struct ScriptAsset {
    /* 000 */ u32 key;  /* StringKey of the name */
    /* 004 */ s32 state;  /* 1 loading, 2 loaded */
    /* 008 */ s32 heapId;  /* 1 from Script_LoadAsset */
    /* 00c */ void *resource;  /* UiPackage */
};

struct Statics_020ebd30 {
    fx32 full, two, pi, degToRad;
};

struct UnkArgs_0204bb30 { const char *f0; };

struct UnkMsg_0204bb30 { u8 pad[0xc]; UnkArgs_0204bb30 *fc; };

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebd30 sAngleConstants_ScriptAudio;
extern char data_0210844c[];

void ScriptAudio_PlayCue(s32 p0, u8 *p1);
void ScriptAudio_PlayCueByName(void *o, UnkMsg_0204bb30 *m);
void ScriptAudio_PlayMusic(s32 p0, u8 *p1);
void ScriptAudio_StopMusic(void);
void ScriptAudio_PlayMenuMusic(void);
void ScriptAudio_StopMenuMusic(void);
void ScriptAudio_StopCueByName(s32 p0, u8 *p1);
void ScriptAudio_IsCuePlayingByName(s32 p0, u8 *p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTAUDIO_H */
