#ifndef GAME_MENU_SCRIPTSYSTEM_H
#define GAME_MENU_SCRIPTSYSTEM_H

#include <nitro/types.h>
#include "base.h"

typedef struct A_Script_WrapInControlChars A_Script_WrapInControlChars;
typedef struct Arg_02055428_Script_DestroyString Arg_02055428_Script_DestroyString;
typedef struct B B;
typedef struct P5274 P5274;
typedef struct P5320 P5320;
typedef struct ScriptSlot ScriptSlot;
typedef struct ScriptString ScriptString;
typedef struct UnkArg_02055274 UnkArg_02055274;
typedef struct UnkArg_020552e0 UnkArg_020552e0;
typedef struct UnkArg_02055320 UnkArg_02055320;
typedef struct UnkArg_02055368 UnkArg_02055368;
typedef struct UnkArg_02055460 UnkArg_02055460;
typedef struct UnkArg_020554a0 UnkArg_020554a0;
typedef struct UnkArg_020556c0 UnkArg_020556c0;
typedef struct UnkItem_02055368 UnkItem_02055368;
typedef struct UnkObj_02055274 UnkObj_02055274;
typedef struct UnkObj_020552e0 UnkObj_020552e0;
typedef struct UnkObj_02055320 UnkObj_02055320;
typedef struct UnkObj_02055368 UnkObj_02055368;
typedef struct UnkPkt_020556c0 UnkPkt_020556c0;
typedef struct UnkStruct_w15arg UnkStruct_w15arg;
typedef struct UnkSub_02055274 UnkSub_02055274;
typedef struct UnkSub_02055320 UnkSub_02055320;
typedef struct UnkSub_02055368 UnkSub_02055368;
typedef struct Val5274 Val5274;
typedef struct Val5320 Val5320;

typedef enum ScriptState {
    SCRIPT_STATE_IDLE = 0,
    SCRIPT_STATE_YIELDED = 1,
    SCRIPT_STATE_WAITING = 2,
    SCRIPT_STATE_3 = 3,
    SCRIPT_STATE_RUNNING = 4
} ScriptState;

struct ScriptString {
    /* 000 */ void **vtable;  /* 0 GetText(self, char **buffer), 4 dtor, 8 deletingDtor */
    /* 004 */ s32 capacity;
    /* 008 */ char *text;
};

struct UnkArg_02055460 {
    u8 pad0[0xc];
    void **val;    /* 0x0c */
};

struct UnkPkt_020556c0 {
    const char *str;
    s32 decs;
};

struct UnkArg_020556c0 {
    u8 pad0[0xc];
    UnkPkt_020556c0 *pkt;
    s32 mode;
    u8 f14[4];
};

struct UnkArg_020554a0 {
    u8 pad0[0xc];
    char **args; /* 0x0c */
};

struct UnkArg_02055368 {
    u8 pad0[0xc];
    s32 *val;      /* 0x0c */
    s32 count;     /* 0x10 */
    u8 f14[4];     /* 0x14 */
};

struct UnkItem_02055368 {
    s32 f0;
};

struct UnkSub_02055368 {
    u8 pad0[4];
    UnkItem_02055368 *item; /* 0x04 */
};

struct UnkObj_02055368 {
    u8 pad0[0x24];
    s32 state;     /* 0x24 */
    UnkSub_02055368 *sub; /* 0x28 */
};

struct UnkArg_020552e0 {
    u8 pad0[8];
    u8 *f8;
    u32 *val;
};

struct UnkObj_020552e0 {
    u8 pad0[0x24];
    s32 f24;
};

struct P5320 { u32 a, b; };

struct Val5320 { P5320 key; u32 f8; };

struct UnkArg_02055320 {
    u8 pad0[8];
    u8 *f8;
    Val5320 *val;
    s32 mode;
    u8 f14[4];
};

struct UnkSub_02055320 {
    u32 *f0;
    u32 *f4;
};

struct UnkObj_02055320 {
    u8 pad0[0x28];
    UnkSub_02055320 *f28;
};

struct P5274 { u32 a, b; };

struct Val5274 { P5274 key; u32 f8; };

struct UnkArg_02055274 {
    u8 pad0[4];
    u8 f4;
    u8 *f8;
    Val5274 *val;
    s32 mode;
    u8 f14[4];
};

struct UnkSub_02055274 {
    u32 *f0;
    ScriptSlot *f4;
};

struct UnkObj_02055274 {
    u8 pad0[0x24];
    s32 f24;
    UnkSub_02055274 *f28;
};

struct A_Script_WrapInControlChars { u8 pad[0xc]; void **val; s32 mode; };

struct B { u8 pad[8]; char *str; };

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02109048[];
extern u8 data_0210904c[];
extern u8 ScriptString_vtable[];
extern char data_02109064[];
extern char data_02109068[];
extern char data_02109070[];
extern char data_02109080[];
extern u8 sCreditsMusicEnabled;

void Script_StartScript(s32 p0, UnkStruct_w15arg *p1);
void Script_StopScript(s32 p0, u8 *p1);
void Script_IsScriptFinished(s32 p0, u8 *p1);
void Script_SetNextState(s32 p0, u8 *p1);
void Script_FadeScreen(s32 p0, u8 *p1);
void Script_IsFadeFinished(s32 p0, s32 p1);
void Script_GetFrontEndEntryPoint(s32 p0, s32 p1);
void Script_GetFrontEndEntryOption(s32 p0, s32 p1);
void Script_SetScriptsPaused(s32 p0, u8 *p1);
void Script_SendMessageAndWait(UnkObj_02055274 *p0, UnkArg_02055274 *p1);
void Script_ReplyMessage(UnkObj_020552e0 *p0, UnkArg_020552e0 *p1);
void Script_SendMessage(UnkObj_02055320 *p0, UnkArg_02055320 *p1);
void Script_ReceiveMessages(UnkObj_02055368 *o, UnkArg_02055368 *p1);
void Script_CreateString(s32 p0, UnkStruct_w15arg *p1);
void Script_DestroyString(s32 p0, Arg_02055428_Script_DestroyString *p1);
s32 ScriptString_dtor(u8 *p0);
void Script_unk_0205545c(void);
void Script_CopyString(s32 p0, UnkArg_02055460 *p1);
void Script_WrapInControlChars(s32 p0, A_Script_WrapInControlChars *p1);
void Script_FormatString(s32 p0, UnkArg_020554a0 *p1);
void Script_RemoveLastChar(s32 p0, UnkStruct_w15arg *p1);
void Script_SetChar(s32 p0, u8 *p1);
void Script_GetStringLength(s32 p0, u8 *p1);
void Script_ToUpper(s32 p0, UnkStruct_w15arg *p1);
void Script_FormatTime(s32 p0, UnkStruct_w15arg *p1);
void Script_IsStringBlank(s32 p0, UnkStruct_w15arg *p1);
void Script_UsesMetricUnits(s32 p0, s32 p1);
void Script_FormatNumber(void *unused, UnkArg_020556c0 *arg);
void Script_SetCreditsMusicEnabled(s32 p0, UnkStruct_w15arg *p1);
void Script_IsCreditsMusicEnabled(s32 p0, s32 p1);
void Script_CountTextLines(s32 p0, UnkStruct_w15arg *p1);
void Script_IsHeaderLine(s32 p0, UnkStruct_w15arg *p1);
s32 ScriptString_deletingDtor(u8 *p0);
void ScriptString_GetText(u8 *p0, u8 *p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTSYSTEM_H */
