/* w14: per-player record returned by FrontEnd_GetPlayerData(gFrontEnd, idx, 1). */
#ifndef W14_PLAYER_H
#define W14_PLAYER_H

#include <nitro/types.h>

typedef struct {
    u8 pad0[5];
    u8 f5; /* bit7: set, bits0-6: value */
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9_b01 : 2;
    u8 f9_b2 : 1;
    u8 f9_hi : 5;
    u8 fa_b0 : 1;
    u8 fa_b1 : 1;
    u8 fa_b2 : 1;
    u8 fa_b3 : 1;
    u8 fa_b45 : 2;
    u8 fa_hi : 2;
} UnkPlayer_w14;

/* 8-byte value object passed to ScriptVariant_Assign, destroyed by ScriptVariant_dtor. */
typedef struct {
    s32 val;
    s32 type;
} UnkVal_w14;

typedef struct {
    u8 pad0[8];
    u8 *f8;   /* argument types */
    s32 *fc;  /* argument values */
    s32 f10;
    u8 f14[1];
} UnkReq_w14;

#ifdef __cplusplus
extern "C" {
#endif
extern void *data_027e018c;
extern void *gFrontEnd;
void *NetManager_GetSession(void *);
u32 NetSession_GetLocalPlayer(void *);
BOOL NetSession_IsPlayerActive(void *, u32);
UnkPlayer_w14 *FrontEnd_GetPlayerData(void *, u32, s32);
void ScriptVariant_Assign(void *, UnkVal_w14 *);
void ScriptVariant_SetInt(void *, s32);
void ScriptVariant_dtor(UnkVal_w14 *);
UnkVal_w14 *ScriptArrayType_GetAt(void *, UnkVal_w14 *, s32);
s32 ScriptVariant_ToInt(UnkVal_w14 *);
void ScriptArrayType_SetAt(void *, UnkVal_w14 *, s32, UnkVal_w14 *);
extern u8 gScriptArrayType[];
#ifdef __cplusplus
}
#endif

#endif
