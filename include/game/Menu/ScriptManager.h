#ifndef GAME_MENU_SCRIPTMANAGER_H
#define GAME_MENU_SCRIPTMANAGER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "engine/Resource/ParamFile.h"
#include "engine/Script/ScriptLibrary.h"
#include "engine/Script/ScriptThread.h"
#include "engine/Script/ScriptVm.h"

typedef struct NameHash NameHash;
typedef struct ScriptAsset ScriptAsset;
typedef struct ScriptLibrary ScriptLibrary;
typedef struct ScriptManagerState ScriptManagerState;
typedef struct ScriptMessage ScriptMessage;
typedef struct ScriptSlot ScriptSlot;
typedef struct ScriptThread ScriptThread;
typedef struct ScriptVariant ScriptVariant;
typedef struct UnkEnt_0204b48c UnkEnt_0204b48c;
typedef struct UnkEnt_0204b8f4 UnkEnt_0204b8f4;
typedef struct UnkStruct_0204b54c UnkStruct_0204b54c;
typedef struct UnkStruct_020ebb84 UnkStruct_020ebb84;

typedef enum ScriptMatchRequest {
    MATCH_REQUEST_ANYBODY = 0,
    MATCH_REQUEST_FRIENDS = 1,
    MATCH_REQUEST_HOST = 4,
    MATCH_REQUEST_JOIN = 5
} ScriptMatchRequest;

struct ScriptManagerState {
    /* 000 */ void *packageData;
    /* 004 */ NameHash packageKey;  /* 02118484 */
    /* 008 */ BOOL isPaused;
    /* 00c */ u32 postedCount;
    /* 010 */ NameHash resourceKey;  /* 02118490 */
    /* 014 */ s32 currentSlot;  /* last started slot */
    /* 018 */ ScriptLibrary library;  /* 02118498 */
};

struct ScriptMessage {
    /* 000 */ u32 wantsReply;
    /* 004 */ StringKey sender;
    /* 008 */ StringKey target;  /* 0 = every script, kept for one frame */
    /* 00c */ StringKey message;  /* 0 = free */
    /* 010 */ ScriptVariant value;
};

struct ScriptSlot {
    /* 000 */ StringKey key;  /* 0 = free */
    /* 004 */ u32 isPausable;
    /* 008 */ ScriptThread thread;  /* vtable 02109004; +2c frames to wait, +30 flag, +24 wait mode */
    /* 03c */ u8 hasReply;
    /* 03d */ u8 pad_3d[0x3];
    /* 040 */ ScriptVariant reply;
};

struct UnkEnt_0204b8f4 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
};

struct UnkStruct_0204b54c {
    void *f0;
    NameHash f4;
    u8 pad8[8];
    NameHash f10;
    u32 f14;
    NameHash f18;
};

struct UnkEnt_0204b48c { u32 f0; u8 pad4[0x38]; u8 f3c; u8 pad3d[3]; u8 f40[8]; };

struct UnkStruct_020ebb84 { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; };

#ifdef __cplusplus
extern "C" {
#endif

extern UnkStruct_0204b54c sScriptManager;
extern NameHash data_02118484;
extern NameHash data_02118490;
extern NameHash data_02118498;
extern u8 sMessagesDtorNode[];
extern u8 sPostedMessagesDtorNode[];
extern u8 sScriptSlotsDtorNode[];
extern ScriptAsset *sScriptAsset;
extern UnkEnt_0204b8f4 data_021184cc[1];
extern UnkEnt_0204b8f4 data_021184d0[1];
extern UnkEnt_0204b8f4 data_021184d4[1];
extern UnkEnt_0204b48c *sScriptSlotPtrs[];
extern ScriptMessage sPostedMessages[];
extern UnkStruct_020ebb84 data_02118508;
extern UnkStruct_020ebb84 data_02118520;
extern UnkStruct_020ebb84 data_02118538;
extern UnkStruct_020ebb84 data_02118550;
extern UnkStruct_020ebb84 data_02118568;
extern UnkStruct_020ebb84 data_02118580;
extern UnkStruct_020ebb84 data_02118598;
extern UnkStruct_020ebb84 data_021185b0;
extern UnkStruct_020ebb84 data_021185c8;
extern UnkStruct_020ebb84 data_021185e0;
extern UnkStruct_020ebb84 data_021185f8;
extern UnkStruct_020ebb84 data_02118610;
extern UnkStruct_020ebb84 data_02118628;
extern UnkStruct_020ebb84 data_02118640;
extern UnkStruct_020ebb84 data_02118658;
extern ScriptMessage sMessages[];
extern UnkStruct_020ebb84 data_02118688;
extern UnkStruct_020ebb84 data_021186a0;
extern UnkStruct_020ebb84 data_021186b8;
extern UnkStruct_020ebb84 data_021186d0;
extern UnkStruct_020ebb84 data_021186e8;
extern UnkStruct_020ebb84 data_02118700;
extern UnkStruct_020ebb84 data_02118718;
extern UnkStruct_020ebb84 data_02118730;
extern UnkStruct_020ebb84 data_02118748;
extern UnkStruct_020ebb84 data_02118760;
extern UnkStruct_020ebb84 data_02118778;
extern UnkStruct_020ebb84 data_02118790;
extern UnkStruct_020ebb84 data_021187a8;
extern UnkStruct_020ebb84 data_021187c0;
extern UnkStruct_020ebb84 data_021187d8;
extern u8 sScriptSlots[];
extern u8 gUiPackageManager[];

void ScriptManager_DeliverMessages(void);
BOOL ScriptManager_PostMessage(u32 a, u32 b, u32 c, void *v, u32 e);
BOOL ScriptManager_GetMessages(s32 key, void *out);
BOOL ScriptManager_Reply(u32 key, void *v);
void ScriptManager_Init(void);
void ScriptManager_Shutdown(void);
BOOL ScriptManager_LoadPackage(const char *a, const char *b);
BOOL ScriptManager_Unload(void);
void *ScriptManager_StartByKey(u32 key, u32 x);
void ScriptManager_Start(s32 p0, s32 p1);
void ScriptManager_Stop(u32 key);
BOOL ScriptManager_IsRunning(u32 key);
void ScriptManager_SetPaused(s32 p0);
void ScriptManager_UpdateAssetLoad(void);
BOOL ScriptManager_IsAssetLoading(const char *s);
void ScriptManager_Update(void);
BOOL ScriptManager_LoadAsset(const char *name, s32 mode);
BOOL ScriptManager_UnloadAsset(const char *s);
void ScriptManager_UnloadAssets(s32 x);
ScriptSlot *ScriptSlot_ctor(ScriptSlot *o);
s32 ScriptThread_dtor(s32 p0);
s32 ScriptSlot_dtor(s32 p0);
void ScriptManager_DestroySlots(void);
void ScriptManager_DestroyPostedMessages(void);
s32 ScriptMessage_dtor(s32 p0);
void ScriptManager_DestroyMessages(void);
void __sinit_ScriptManager_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTMANAGER_H */
