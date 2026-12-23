#ifndef LIBS_DWC_LOGIN_DWC_LOGIN_H
#define LIBS_DWC_LOGIN_DWC_LOGIN_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkCtx_02120450 UnkCtx_02120450;
typedef struct UnkMsg_02090a80 UnkMsg_02090a80;
typedef struct UnkMsg_02090d38 UnkMsg_02090d38;

struct UnkCtx_02120450 {
    u32 *unk0;
    s32 state;     /* 0x04 */
    u32 unk8;
    u32 unkC;
    u32 unk10;
    void (*cb)(s32, s32, u32); /* 0x14 */
    u32 unk18;
    u32 unk1C;
    u8 pad20[0x10];
    u32 unk30;
    u64 tick;      /* 0x34 */
    u8 unk3C[0xc]; /* 0x3c */
    u8 unk48[0x100]; /* 0x48 */
    u8 unk148[0x118]; /* 0x148 */
};

struct UnkMsg_02090a80 {
    s32 f0;
    s32 f4;
};

struct UnkMsg_02090d38 {
    s32 f0;
    s32 f4;
    u8 pad8[0x86];
    char name[1];   /* 0x8e */
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210ebbc[];
extern UnkCtx_02120450 *spLoginControl_dwc_login;

void DWCi_LoginInit(UnkCtx_02120450 *p, u32 a1, u32 *a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3);
s32 DWCi_LoginAsync(void);
void DWCi_LoginProcess(void);
s32 DWCi_GetUserData(void);
void DWCi_StopLogin(s32 err, s32 code);
void DWCi_ShutdownLogin(void);
void DWCi_CloseLogin(void);
s32 DWCi_HandleGPError_dwc_login(s32 code);
void DWCi_GPConnectCallback(void *conn, UnkMsg_02090a80 *m);
void DWCi_GPConnect(u32 a0, s32 state);
void DWCi_RemoteLogin(void);
void DWCi_RemoteLoginProcess(void);
void DWCi_GPGetInfoCallback_Login(void *conn, UnkMsg_02090d38 *m);
s32 DWCi_CheckLogin(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_LOGIN_DWC_LOGIN_H */
