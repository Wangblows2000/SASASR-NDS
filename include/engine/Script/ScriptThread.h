#ifndef ENGINE_SCRIPT_SCRIPTTHREAD_H
#define ENGINE_SCRIPT_SCRIPTTHREAD_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Script/ScriptVm.h"

typedef struct ScriptSlot ScriptSlot;
typedef struct ScriptThread ScriptThread;
typedef struct ScriptThreadContext ScriptThreadContext;
typedef struct ScriptVm ScriptVm;
typedef struct UnkEnt_02054464 UnkEnt_02054464;

typedef enum ScriptType {
    SCRIPT_TYPE_NIL = 0,
    SCRIPT_TYPE_FLOAT = 1,
    SCRIPT_TYPE_INT = 2,
    SCRIPT_TYPE_UINT = 3,
    SCRIPT_TYPE_FUNCPTR = 4,
    SCRIPT_TYPE_STRING = 5,
    SCRIPT_TYPE_CONST_STRING = 6,
    SCRIPT_TYPE_NATIVE = 7,
    SCRIPT_TYPE_ARRAY = 8,
    SCRIPT_TYPE_MAP = 9
} ScriptType;

typedef enum ScriptTypeId {
    SCRIPT_TYPE_COUNT = 128
} ScriptTypeId;

struct ScriptThread {
    /* 000 */ ScriptVm base;
    /* 028 */ ScriptThreadContext *context;  /* read by the message natives */
    /* 02c */ s32 waitFrames;  /* +2c -1 = no end */
    /* 030 */ u8 unk_30;  /* second argument of ScriptThread_SetProgram, always 1; no reader found */
};

struct ScriptThreadContext {
    /* 000 */ ScriptThread *thread;
    /* 004 */ ScriptSlot *slot;  /* 0 when Stop is called by the script manager */
};

typedef void (*UnkFn_02054464)(void *self, s32 *msg);

struct UnkEnt_02054464 {
    UnkFn_02054464 *tab;
    u32 n;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkEnt_02054464 kScriptLibraries[];
extern u8 ScriptThread_vtable[];
extern u8 data_02109024[];

s32 ScriptThread_ctor(u8 *p0);
void ScriptThread_CallNative(void *self, s32 *msg);
void ScriptThread_unk_02054488(void);
void ScriptThread_CallFunction(u8 *o, s32 a, s32 b, s32 c, s32 e);
void ScriptThread_CallMain(u8 *p0, s32 p1, s32 p2, s32 p3);
void ScriptThread_Resume(u8 *p0, s32 p1, s32 p2, s32 p3);
void ScriptThread_unk_020544b0(void);
void ScriptVm_OnPrint(void);
s32 ScriptThread_deletingDtor(s32 p0);
s32 ScriptThread_dtorMember(s32 p0);
void ScriptThread_SetProgram(s32 p0, u8 *p1, s32 p2);
s32 ScriptThread_Start(ScriptThread *o, s32 a);
BOOL ScriptThread_Update(ScriptThread *o, s32 a);
void ScriptThread_Stop(void *o, s32 a);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SCRIPT_SCRIPTTHREAD_H */
