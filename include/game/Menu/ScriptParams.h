#ifndef GAME_MENU_SCRIPTPARAMS_H
#define GAME_MENU_SCRIPTPARAMS_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkHandle_0204bbf8 UnkHandle_0204bbf8;
typedef struct UnkHandle_0204bde8 UnkHandle_0204bde8;
typedef struct UnkHandle_0204bfd8 UnkHandle_0204bfd8;
typedef struct UnkHandle_0204c1c8 UnkHandle_0204c1c8;
typedef struct UnkHandle_0204c3b8 UnkHandle_0204c3b8;
typedef struct UnkMsg_0204bbf8 UnkMsg_0204bbf8;
typedef struct UnkMsg_0204bde8 UnkMsg_0204bde8;
typedef struct UnkMsg_0204bfd8 UnkMsg_0204bfd8;
typedef struct UnkMsg_0204c1c8 UnkMsg_0204c1c8;
typedef struct UnkMsg_0204c3b8 UnkMsg_0204c3b8;
typedef struct UnkVal_0204bbf8 UnkVal_0204bbf8;
typedef struct UnkVal_0204bde8 UnkVal_0204bde8;
typedef struct UnkVal_0204bfd8 UnkVal_0204bfd8;
typedef struct UnkVal_0204c1c8 UnkVal_0204c1c8;
typedef struct UnkVal_0204c3b8 UnkVal_0204c3b8;
typedef struct W9KEnt W9KEnt;

struct W9KEnt {
    u32 key;
    u32 unk4;
    s32 value;
};

struct UnkHandle_0204c1c8 {
    u32 v;
};

struct UnkVal_0204c1c8 {
    UnkHandle_0204c1c8 h;
    u32 type;
};

struct UnkMsg_0204c1c8 {
    u8 pad0[0xc];
    u32 *args;
    u8 pad10[4];
    UnkVal_0204c1c8 out;
};

struct UnkHandle_0204c3b8 {
    u32 v;
};

struct UnkVal_0204c3b8 {
    UnkHandle_0204c3b8 h;
    u32 type;
};

struct UnkMsg_0204c3b8 {
    u8 pad0[0xc];
    u32 *args;
    u8 pad10[4];
    UnkVal_0204c3b8 out;
};

struct UnkHandle_0204bfd8 {
    u32 v;
};

struct UnkVal_0204bfd8 {
    UnkHandle_0204bfd8 h;
    u32 type;
};

struct UnkMsg_0204bfd8 {
    u8 pad0[0xc];
    u32 *args;
    u8 pad10[4];
    UnkVal_0204bfd8 out;
};

struct UnkHandle_0204bbf8 {
    u32 v;
};

struct UnkVal_0204bbf8 {
    UnkHandle_0204bbf8 h;
    u32 type;
};

struct UnkMsg_0204bbf8 {
    u8 pad0[0xc];
    u32 *args;
    u8 pad10[4];
    UnkVal_0204bbf8 out;
};

struct UnkHandle_0204bde8 {
    u32 v;
};

struct UnkVal_0204bde8 {
    UnkHandle_0204bde8 h;
    u32 type;
};

struct UnkMsg_0204bde8 {
    u8 pad0[0xc];
    u32 *args;
    u8 pad10[4];
    UnkVal_0204bde8 out;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02108454[];

void ScriptParams_GetRacerParam(void *self, UnkMsg_0204bbf8 *m);
void ScriptParams_GetTrackParam(void *self, UnkMsg_0204bde8 *m);
void ScriptParams_GetMusicParam(void *self, UnkMsg_0204bfd8 *m);
void ScriptParams_GetGrandPrixCupParam(void *self, UnkMsg_0204c1c8 *m);
void ScriptParams_GetMissionParam(void *self, UnkMsg_0204c3b8 *m);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTPARAMS_H */
