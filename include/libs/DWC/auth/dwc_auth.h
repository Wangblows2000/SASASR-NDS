#ifndef LIBS_DWC_AUTH_DWC_AUTH_H
#define LIBS_DWC_AUTH_DWC_AUTH_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/ac/ac_main.h"

typedef struct DWCAuthParam DWCAuthParam;
typedef struct UnkStruct_0210c0c4 UnkStruct_0210c0c4;
typedef struct UnkStruct_02129724_DWCi_Auth_StartRequest UnkStruct_02129724_DWCi_Auth_StartRequest;
typedef struct W24Mod W24Mod;

struct DWCAuthParam {
    /* 000 */ u16 ingamesn[26];  /* UTF-16 in-game name, word 25 is forced to 0 */
    /* 034 */ char gsbrcd [12];  /* byte 11 is forced to 0; game code (4) and player id (7 digits, base 32), the end of the GameSpy login name */
    /* 040 */ DWCAllocFn alloc;
    /* 044 */ DWCFreeFn free;
};

struct W24Mod {
    u32 f0;
    u8 *ctx;
};

struct UnkStruct_0210c0c4 {
    char *name;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
};

struct UnkStruct_02129724_DWCi_Auth_StartRequest {
    u32 f0;
    u32 f4;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210c0c0[];
extern UnkStruct_0210c0c4 gAuthHttpParam_dwc_auth;
extern u8 data_0210c0e0[];
extern char data_0210c100[];
extern char data_0210c108[];
extern char data_0210c114[];
extern char data_0210c120[];
extern char data_0210c128[];
extern char data_0210c130[];
extern char data_0210c13c[];
extern char data_0210c148[];
extern char data_0210c154[];
extern char data_0210c160[];
extern char data_0210c168[];
extern char data_0210c170[];
extern char data_0210c178[];
extern char data_0210c17c[];
extern char data_0210c184[];
extern u8 data_0210c190[];
extern u8 data_0210c1b8[];
extern W24Mod sAuth_dwc_auth;
extern u8 data_0211bf88[];
extern u8 sWiFiInfo_dwc_auth[];
extern s32 gIsHotspotRedirected_dwc_netcheck;
extern int errno;

void DWC_Auth_SetServerUrl(s32 p0);
s32 DWC_Auth_GetServerUrl(void);
s32 DWC_Auth_Create(DWCAuthParam *cfg, u32 arg);
void DWCi_Auth_StartThread(void);
void DWC_Auth_Abort(void);
void DWC_Auth_Destroy(void);
void DWC_Auth_Join(void);
s32 DWC_Auth_GetError(void);
void DWC_Auth_GetResult(s32 *out);
s32 DWCi_Auth_StartRequest(s32 mode);
void DWCi_Auth_Thread(void);
s32 DWCi_Auth_HandleReply(void);
s32 DWCi_Auth_ReadResultItems(void);
s32 DWCi_Auth_AddLoginItems(void *a, const char *b, const u16 *c);
void DWCi_Auth_SetError(s32 p0);
s32 DWC_Auth_GetServerType(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AUTH_DWC_AUTH_H */
