#include <nitro/types.h>
#include "libs/DWC/login/dwc_login.h"
#include "libs/DWC/auth/dwc_naslogin.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/base/dwc_platform.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/DWC/main/dwc_main.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/GameSpy/gp/gp.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login;
typedef struct UnkCtx_w63_02120450_DWCi_RemoteLogin UnkCtx_w63_02120450_DWCi_RemoteLogin;
typedef struct UnkStruct_02120450 UnkStruct_02120450;
typedef struct UnkSub_02090a80 UnkSub_02090a80;
typedef struct UnkSub_w63_02120450 UnkSub_w63_02120450;

struct UnkSub_02090a80 {
    u8 pad[0x1c];
    s32 f1c;
};

struct UnkStruct_02120450 {
    u32 f0;
    s32 f4;
    u8 pad8[0xc];
    void (*f14)(u32 a, s32 b, u32 c);
    u32 f18;
    UnkSub_02090a80 *f1c;
    u8 pad20[0x10];
    u32 f30;
};

struct UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login {
    u32 f0;
    s32 f4;                     /* 0x04 */
    u8 pad8[4];
    u32 fc;                     /* 0x0c */
    u32 f10;                    /* 0x10 */
    void (*f14)(u32 a, s32 b, u32 c);  /* 0x14 */
    u32 f18;                    /* 0x18 */
    DWCUserData *f1c;   /* 0x1c */
    u8 pad20[0x10];
    u32 f30;                    /* 0x30 */
    u8 pad34[8];
    DWCFriendData f3c;              /* 0x3c */
    u8 pad48[0x248 - 0x48];
    char f248[9];               /* 0x248 */
    char f251[1];               /* 0x251 */
};

struct UnkSub_w63_02120450 {
    u8 pad0[4];
    DWCFriendData f4;       /* 0x04 */
    u8 pad10[0x10 - 0x10];
    u8 f10[0x14];       /* 0x10 */
    u32 f24;            /* 0x24 */
};

struct UnkCtx_w63_02120450_DWCi_RemoteLogin {
    u32 f0;
    s32 f4;                     /* 0x04 */
    u8 pad8[4];
    u32 fc;                     /* 0x0c */
    u32 f10;                    /* 0x10 */
    void (*f14)(u32 a, s32 b, u32 c);  /* 0x14 */
    u32 f18;                    /* 0x18 */
    UnkSub_w63_02120450 *f1c;   /* 0x1c */
    u8 pad20[0x10];
    u32 f30;                    /* 0x30 */
    u8 pad34[8];
    DWCFriendData f3c;              /* 0x3c */
    u8 pad48[0x248 - 0x48];
    char f248[9];               /* 0x248 */
    char f251[1];               /* 0x251 */
};

#pragma thumb on

void DWCi_LoginInit(UnkCtx_02120450 *p, u32 a1, u32 *a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    spLoginControl_dwc_login = p;
    MI_CpuFill8(p, 0, 0x260);
    spLoginControl_dwc_login->unk0 = a2;
    spLoginControl_dwc_login->state = 0;
    spLoginControl_dwc_login->unk8 = a3;
    spLoginControl_dwc_login->unkC = s0;
    spLoginControl_dwc_login->unk10 = s1;
    spLoginControl_dwc_login->cb = (void (*)(s32, s32, u32))s2;
    spLoginControl_dwc_login->unk18 = s3;
    spLoginControl_dwc_login->unk1C = a1;
    DWCi_NasLogin_IsUserIdAuthentic();
}

s32 DWCi_LoginAsync(void) {
    s32 t0 = ((s32 (*)())DWCi_RemoteLogin)();
    if (t0 != 0) {
        *(u32 *)((u8 *)*(u32 *)((u8 *)&spLoginControl_dwc_login) + 0x4) = 1;
        *(u32 *)((u8 *)*(u32 *)((u8 *)&spLoginControl_dwc_login) + 0x30) = 0;
        return 1;
    }
    return 0;
}

void DWCi_LoginProcess(void) {
    if (spLoginControl_dwc_login == 0 || DWCi_IsError()) {
        return;
    }
    switch (spLoginControl_dwc_login->state) {
    case 0:
        break;
    case 1:
        DWCi_RemoteLoginProcess();
        break;
    case 2:
    case 3:
    case 4:
        if (spLoginControl_dwc_login->unk0 && *spLoginControl_dwc_login->unk0) {
            gpProcess((u8 **)spLoginControl_dwc_login->unk0);
        }
        if (spLoginControl_dwc_login->unk30) {
            if (60000 < _ll_udiv((OS_GetTick() - spLoginControl_dwc_login->tick) << 6, 0x82ea)) {
                DWCi_StopLogin(6, 0xffff1172);
                spLoginControl_dwc_login->unk30 = 0;
            }
        }
        break;
    case 5:
        break;
    }
}

s32 DWCi_GetUserData(void) {
    s32 t0 = *(u32 *)((u8 *)&spLoginControl_dwc_login);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x1c);
    }
    return 0;
}

void DWCi_StopLogin(s32 err, s32 code) {
    if (spLoginControl_dwc_login == 0 || err == 0) {
        return;
    }
    DWCi_SetError(err, code);
    if (spLoginControl_dwc_login->cb) {
        spLoginControl_dwc_login->cb(err, 0, spLoginControl_dwc_login->unk18);
    }
    DWCi_CloseLogin();
}

void DWCi_ShutdownLogin(void) {
    s32 t0 = DWCi_NasLogin_IsDone();
    if (t0 == 0) {
        DWCi_NasLogin_Abort();
    }
    *(u32 *)((u8 *)&spLoginControl_dwc_login) = 0;
}

void DWCi_CloseLogin(void) {
    s32 t0 = *(u32 *)((u8 *)&spLoginControl_dwc_login);
    if (t0 != 0) {
        ((s32 (*)())DWCi_NasLogin_Free)(t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)&spLoginControl_dwc_login) + 0x4) = 0;
        *(u32 *)((u8 *)*(u32 *)((u8 *)&spLoginControl_dwc_login) + 0x30) = 0;
    }
}

s32 DWCi_HandleGPError_dwc_login(s32 code) {
    s32 err;
    s32 sub;
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 1:
        err = 9;
        sub = -1;
        break;
    case 2:
        err = 9;
        sub = -2;
        break;
    case 3:
        err = 6;
        sub = -10;
        break;
    case 4:
        err = 6;
        sub = -20;
        break;
    }
    DWCi_StopLogin(err, sub - 61000);
    return code;
}

void DWCi_GPConnectCallback(void *conn, UnkMsg_02090a80 *m) {
    char buf[31];
    char buf2[51];

    (*(UnkStruct_02120450 * *)&spLoginControl_dwc_login)->f30 = 0;
    OS_SNPrintf(buf, 0x1f, data_0210ebbc, DWCi_GetPlatformName(), DWCi_unk_020759a0());
    gpSetInfosA(conn, 0x704, (int)buf);
    if (((BOOL (*)(void))DWCi_HandleGPError_dwc_login)()) {
        return;
    }
    DWCi_Acc_U64ToString32(DWCi_NasLogin_GetUserId(), 0x2b, buf2);
    gpSetInfosA(conn, 0x717, (int)buf2);
    if (((BOOL (*)(void))DWCi_HandleGPError_dwc_login)()) {
        return;
    }
    gpSetInfosA(conn, 0x708, (int)DWCi_GetGameCodeString());
    if (((BOOL (*)(void))DWCi_HandleGPError_dwc_login)()) {
        return;
    }
    if (m->f0 == 0) {
    if ((*(UnkStruct_02120450 * *)&spLoginControl_dwc_login)->f4 == 2) {
        if ((*(UnkStruct_02120450 * *)&spLoginControl_dwc_login)->f1c->f1c == m->f4) {
            (*(UnkStruct_02120450 * *)&spLoginControl_dwc_login)->f4 = 5;
            DWCi_SetMatchGPStatus(1);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_login)()) {
                return;
            }
            (*(UnkStruct_02120450 * *)&spLoginControl_dwc_login)->f14(0, m->f4, (*(UnkStruct_02120450 * *)&spLoginControl_dwc_login)->f18);
            if (DWCi_GT2Startup()) {
                return;
            }
            DWCi_SetMatchProfileId(m->f4);
            DWCi_RegisterReservedMatchKeys();
        } else {
            DWCi_StopLogin(6, -60000);
        }
    } else if ((*(UnkStruct_02120450 * *)&spLoginControl_dwc_login)->f4 == 3) {
        ((void (*)(void *, s32, u32, u32, void *, u32))gpGetInfo)(conn, m->f4, 0, 0, DWCi_GPGetInfoCallback_Login, 0);
        if (((BOOL (*)(void))DWCi_HandleGPError_dwc_login)()) {
            return;
        }
    }
    } else {
        ((BOOL (*)(void))DWCi_HandleGPError_dwc_login)();
    }
}

void DWCi_GPConnect(u32 a0, s32 state) {
    u64 t = OS_GetTick();
    spLoginControl_dwc_login->tick = t;
    spLoginControl_dwc_login->unk30 = 1;
    if (DWCi_HandleGPError_dwc_login(gpConnectPreAuthenticatedA((u8 **)spLoginControl_dwc_login->unk0, spLoginControl_dwc_login->unk48, spLoginControl_dwc_login->unk148, 1, 0, (Cb_020a3070)a0, 0)) == 0) {
        spLoginControl_dwc_login->state = state;
    }
}

#pragma thumb reset

/* context pointed to by spLoginControl_dwc_login (w63 view) */

#pragma thumb on

void DWCi_RemoteLogin(void) {
    u64 v;

    if (((BOOL (*)(UnkSub_w63_02120450 *))DWCi_Acc_IsAuthentic)((*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f1c)) {
        DWCi_Acc_LoginIdToUserName((*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f1c->f10, (*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f1c->f24, (*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f248);
        v = DWCi_Acc_GetUserId((const u32 *)(*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f1c->f10);
    } else {
        if (!((BOOL (*)(DWCFriendData *))DWCi_Acc_IsValidLoginId)(&(*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f3c)) {
            if (DWCi_Acc_CheckConsoleUserId(&(*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f1c->f4)) {
                (*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f3c = (*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f1c->f4;
            } else {
                DWCi_Acc_CreateTempLoginId(&(*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f3c);
            }
        } else {
            DWCi_Acc_SetPlayerId((u8 *)&(*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f3c, (u32)((OS_GetTick() * 0x5d588b656c078965ULL + 0x269ec3) >> 32));
        }
        DWCi_Acc_LoginIdToUserName(&(*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f3c, (*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->fc, (*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f248);
        v = 0;
    }
    DWCi_NasLogin_StartAsync((const void *)(*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f10, (*(UnkCtx_w63_02120450_DWCi_RemoteLogin * *)&spLoginControl_dwc_login)->f251, v, (u32)DWC_Alloc, (u32)DWC_Free);
}

void DWCi_RemoteLoginProcess(void) {
    s32 n;
    DWCi_NasLogin_Process();
    if (!DWCi_NasLogin_IsDone()) {
        return;
    }
    if (DWCi_NasLogin_IsSucceeded()) {
        DWCi_NasLogin_GetToken(spLoginControl_dwc_login->unk48, spLoginControl_dwc_login->unk148);
        DWCi_NasLogin_Free();
        if (((BOOL (*)(u32))DWCi_Acc_IsAuthentic)(spLoginControl_dwc_login->unk1C)) {
            DWCi_GPConnect((u32)DWCi_GPConnectCallback, 2);
            return;
        }
        ((void (*)(u8 *, u64))DWCi_Acc_SetUserId)(spLoginControl_dwc_login->unk3C, DWCi_NasLogin_GetUserId());
        DWCi_GPConnect((u32)DWCi_GPConnectCallback, 3);
        return;
    }
    n = DWCi_NasLogin_GetErrorCode();
    if (n <= -29000) {
        DWCi_StopLogin(9, n);
        return;
    }
    DWCi_StopLogin(2, n);
}

#pragma thumb reset

/* context pointed to by spLoginControl_dwc_login (w63 view) */

#pragma thumb on

void DWCi_GPGetInfoCallback_Login(void *conn, UnkMsg_02090d38 *m) {
    char buf[21];
    char buf2[21];
    char buf3[21];

    if (m->f0 != 0) {
        return;
    }
    if ((*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->f4 == 3) {
        if (m->name[0] == 0) {
            DWCi_Acc_LoginIdToUserName(&(*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->f1c->tempLoginId, (*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->fc, buf);
            gpSetInfosA(conn, 0x705, (int)buf);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_login)()) {
                return;
            }
            (*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->f4 = 4;
            ((void (*)(void *, s32, u32, u32, void *, u32))gpGetInfo)(conn, m->f4, 0, 0, DWCi_GPGetInfoCallback_Login, 0);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_login)()) {
                return;
            }
        } else {
            gpDisconnect(conn);
            DWCi_RemoteLogin();
            (*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->f4 = 1;
        }
    } else if ((*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->f4 == 4) {
        DWCi_Acc_LoginIdToUserName(&(*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->f1c->tempLoginId, (*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->fc, buf2);
        if (strcmp(m->name, buf2) == 0) {
            DWCi_Acc_LoginIdToUserName(&(*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->f3c, (*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->fc, buf3);
            DWCi_Acc_SetLoginIdToUserData((*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->f1c, &(*(UnkCtx_w63_02120450_DWCi_GPGetInfoCallback_Login * *)&spLoginControl_dwc_login)->f3c, m->f4);
            gpDisconnect(conn);
            DWCi_GPConnect((u32)DWCi_GPConnectCallback, 2);
        } else {
            ((void (*)(void *, s32, u32, u32, void *, u32))gpGetInfo)(conn, m->f4, 0, 0, DWCi_GPGetInfoCallback_Login, 0);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_login)()) {
                return;
            }
        }
    }
}

s32 DWCi_CheckLogin(void) {
    s32 t0 = *(u32 *)((u8 *)&spLoginControl_dwc_login);
    if (t0 != 0) {
        if (*(u32 *)((u8 *)t0 + 0x4) == 5) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset

