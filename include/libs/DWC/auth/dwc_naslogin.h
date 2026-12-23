#ifndef LIBS_DWC_AUTH_DWC_NASLOGIN_H
#define LIBS_DWC_AUTH_DWC_NASLOGIN_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCAuthResult DWCAuthResult;
typedef struct DWCNasLogin DWCNasLogin;

struct DWCAuthResult {
    /* 000 */ s32 code;  /* see above */
    /* 004 */ char returncd [4];
    /* 008 */ char datetime [0xf];
    /* 017 */ char locator [0x33];
    /* 04a */ char token [0x12d];  /* for the GameSpy login */
    /* 177 */ char challenge [9];
    /* 180 */ char cookie [0x41];  /* Set-Cookie, cut after 0x2b characters */
    /* 1c1 */ u8 pad_1c1[3];
};

struct DWCNasLogin {
    /* 000 */ s32 isDone;
    /* 004 */ s32 errorCode;  /* negative DWCAuthResult.code */
    /* 008 */ s32 isSucceeded;
    /* 00c */ u64 loginUserId;  /* written only */
    /* 014 */ u64 startTick;  /* written only */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210c1dc[];
extern u8 data_0210c204[];
extern u8 data_0210c228[];
extern u8 sNasLogin_dwc_naslogin[];
extern u8 sAuthParam_dwc_naslogin[];
extern u8 data_0211bff4[];
extern u8 sHttp_dwc_naslogin[];

BOOL DWC_Auth_SetServerType(s32 m);
void DWCi_NasLogin_Clear(void);
BOOL DWCi_NasLogin_StartAsync(const void *a, const void *b, u64 c, u32 e, u32 f);
void DWCi_NasLogin_Abort(void);
void DWCi_NasLogin_Process(void);
s32 DWCi_NasLogin_IsDone(void);
s32 DWCi_NasLogin_IsSucceeded(void);
s32 DWCi_NasLogin_GetErrorCode(void);
void DWCi_NasLogin_GetToken(char *name, char *code);
void DWCi_NasLogin_Free(void);
u64 DWCi_NasLogin_GetUserId(void);
u32 DWCi_NasLogin_IsUserIdAuthentic(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AUTH_DWC_NASLOGIN_H */
