#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
} UnkSub_02090a80;

typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0xc];
    void (*f14)(u32 a, s32 b, u32 c);
    u32 f18;
    UnkSub_02090a80 *f1c;
    u8 pad20[0x10];
    u32 f30;
} UnkStruct_02120450;

typedef struct {
    s32 f0;
    s32 f4;
} UnkMsg_02090a80;

extern UnkStruct_02120450 *spLoginControl_dwc_login;
extern char data_0210ebbc[];

u32 DWCi_GetPlatformName(void);
u64 DWCi_unk_020759a0(void);
s32 OS_SNPrintf(char *dst, u32 n, const char *fmt, ...);
void gpSetInfosA(void *conn, u32 id, const char *val);
BOOL DWCi_HandleGPError_dwc_login(void);
u64 DWCi_NasLogin_GetUserId(void);
void DWCi_Acc_U64ToString32(u64 v, u32 base, char *out);
char *DWCi_GetGameCodeString(void);
void DWCi_SetMatchGPStatus(u32 v);
BOOL DWCi_GT2Startup(void);
void DWCi_SetMatchProfileId(s32 v);
void DWCi_RegisterReservedMatchKeys(void);
void DWCi_StopLogin(u32 a, s32 b);
void gpGetInfo(void *conn, s32 a, u32 b, u32 c, void *fn, u32 d);
void DWCi_GPGetInfoCallback_Login(void);

void DWCi_GPConnectCallback(void *conn, UnkMsg_02090a80 *m) {
    char buf[31];
    char buf2[51];

    spLoginControl_dwc_login->f30 = 0;
    OS_SNPrintf(buf, 0x1f, data_0210ebbc, DWCi_GetPlatformName(), DWCi_unk_020759a0());
    gpSetInfosA(conn, 0x704, buf);
    if (DWCi_HandleGPError_dwc_login()) {
        return;
    }
    DWCi_Acc_U64ToString32(DWCi_NasLogin_GetUserId(), 0x2b, buf2);
    gpSetInfosA(conn, 0x717, buf2);
    if (DWCi_HandleGPError_dwc_login()) {
        return;
    }
    gpSetInfosA(conn, 0x708, DWCi_GetGameCodeString());
    if (DWCi_HandleGPError_dwc_login()) {
        return;
    }
    if (m->f0 == 0) {
    if (spLoginControl_dwc_login->f4 == 2) {
        if (spLoginControl_dwc_login->f1c->f1c == m->f4) {
            spLoginControl_dwc_login->f4 = 5;
            DWCi_SetMatchGPStatus(1);
            if (DWCi_HandleGPError_dwc_login()) {
                return;
            }
            spLoginControl_dwc_login->f14(0, m->f4, spLoginControl_dwc_login->f18);
            if (DWCi_GT2Startup()) {
                return;
            }
            DWCi_SetMatchProfileId(m->f4);
            DWCi_RegisterReservedMatchKeys();
        } else {
            DWCi_StopLogin(6, -60000);
        }
    } else if (spLoginControl_dwc_login->f4 == 3) {
        gpGetInfo(conn, m->f4, 0, 0, DWCi_GPGetInfoCallback_Login, 0);
        if (DWCi_HandleGPError_dwc_login()) {
            return;
        }
    }
    } else {
        DWCi_HandleGPError_dwc_login();
    }
}

#pragma thumb reset
