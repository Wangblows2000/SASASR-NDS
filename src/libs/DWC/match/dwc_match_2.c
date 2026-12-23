#include <nitro/types.h>
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/main/dwc_main.h"
#include "libs/GameSpy/gt2/gt2Main.h"
#include "libs/GameSpy/qr2/qr2.h"
#include "libs/GameSpy/serverbrowsing/sb_server.h"
#include "libs/GameSpy/serverbrowsing/sb_serverbrowsing.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

s32 DWC_GetMatchIntValue(s32 a, s32 b, s32 c) {
    void *p;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)() == NULL || DWCi_IsError()) {
        return c;
    }
    p = ((void * (*)(void *, s32))ServerBrowserGetServer)(((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->serverBrowser, a);
    if (p != NULL) {
        c = SBServerGetIntValue(p, (const char *)b, c);
    }
    return c;
}

s32 DWC_GetMatchState(void) {
    s32 t0 = DWCi_GetMatchCnt();
    if (t0 != 0) {
        s32 t1 = DWCi_GetMatchCnt();
        return *(u32 *)((u8 *)t1 + 0x61c);
    }
    return 0;
}

s32 DWC_GetGroupID(void) {
    s32 t0 = ((s32 (*)())DWCi_GetMatchCnt)();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)())DWCi_GetMatchCnt)(t0);
    return *(u32 *)((u8 *)t1 + 0x790);
}

void DWC_RequestSuspendMatchAsync(void) {
    ((s32 (*)())DWCi_RequestSuspendMatchAsync)();
}

s32 DWC_GetSuspendMatch(void) {
    s32 r = -1;
    u32 m;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)() == NULL) {
        return 0;
    }
    if (!DWCi_GetHostState()) {
        return 0;
    }
    m = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->suspendBitmap;
    m &= DWC_GetAIDBitmap();
    if (!DWCi_IsOwnSuspendValid()) {
        m &= ~(1 << DWC_GetMyAID());
    }
    if ((DWC_GetAIDBitmap() ^ m) == 0) {
        r = 1;
    } else if ((DWC_GetAIDBitmap() & m) == 0) {
        r = 0;
    }
    if (r != -1) {
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isSuspended = (r == 1);
    }
    return ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isSuspended;
}

#define F32(o) (*(u32 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))
#define F16(o) (*(u16 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))
#define F8(o) (*(u8 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))

void DWCi_MatchInit(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    u8 *p;
    ((void (*)(void))DWCi_SetMatchCnt)();
    F32(0) = a1;
    F32(4) = a2;
    F32(8) = a3;
    F32(0x10) = 0;
    F32(0x5d8) = 0;
    F16(0x5d4) = 0;
    F32(0x5e0) = 0;
    DWCi_SetMatchStatus(0);
    F8(0x19) = 0;
    F32(0x678) = 0;
    F32(0x684) = s0;
    F32(0x688) = s1;
    F32(0x68c) = s2;
    F32(0x690) = s3;
    MI_CpuFill8(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x694, 0, 0x40);
    F32(0x6d4) = 0;
    F32(0x770) = 0;
    F32(0x774) = 0;
    F32(0x780) = 0;
    F32(0x784) = 0;
    F32(0x788) = 0;
    F32(0x78c) = 0;
    F32(0x790) = 0;
    F8(0x794) = 0;
    F32(0x798) = 0;
    F8(0x15) = 0;
    F8(0x16) = 0;
    p = ((u8 * (*)(void))DWCi_GetMatchCnt)();
    *(u32 *)(p + 0x5f0) = 0;
    *(u32 *)(p + 0x5f4) = 0;
    F32(0x7c8) = 0;
    F32(0x7d4) = 1;
    F8(0x7b5) = 0;
    F8(0x7b6) = 0;
    F32(0x7b0) = 0;
    DWCi_NodeInfoList_Clear();
    DWCi_ClearNewNodeInfo();
    DWCi_ClearGameMatchKeys();
    DWCi_InitMatchParam(0);
}

#define F32_DWCi_QR2Startup(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_QR2Startup(void) {
    s32 i;
    s32 rc;
    if (F32_DWCi_QR2Startup(0x10) != 0) {
        return 0;
    }
    for (i = 0; i < 1; i++) {
        rc = qr2_init_socketA((Obj_020b0784 **)(DWCi_GetMatchCnt() + 0x10), gt2GetSocketSOCKET((u8 *)**(u32 **)(DWCi_GetMatchCnt() + 4)),
                           gt2GetLocalPort((u8 *)**(u32 **)(DWCi_GetMatchCnt() + 4)), (const char *)F32_DWCi_QR2Startup(0x684), (const char *)F32_DWCi_QR2Startup(0x688), 1, 1,
                           (s32)DWCi_QR2ServerKeyCallback, (s32)DWCi_QR2PlayerKeyCallback, (s32)DWCi_QR2TeamKeyCallback, (s32)DWCi_QR2KeyListCallback, (s32)DWCi_QR2CountCallback,
                           (s32)DWCi_QR2AddErrorCallback, 0);
        if (rc == 0) {
            break;
        }
        qr2_shutdown(F32_DWCi_QR2Startup(0x10));
        F32_DWCi_QR2Startup(0x10) = 0;
        if (rc != 3 || i == 0) {
            DWCi_HandleQR2Error(rc);
            return rc;
        }
    }
    F32_DWCi_QR2Startup(0x5d8) = 0;
    *(u16 *)(DWCi_GetMatchCnt() + 0x5d4) = 0;
    qr2_register_publicaddress_callback(F32_DWCi_QR2Startup(0x10), (s32)DWCi_QR2PublicAddrCallback);
    qr2_register_natneg_callback(F32_DWCi_QR2Startup(0x10), (s32)DWCi_QR2NatnegCallback);
    qr2_register_clientmessage_callback(F32_DWCi_QR2Startup(0x10), (s32)DWCi_QR2ClientMsgCallback);
    DWCi_RegisterReservedMatchKeys();
    qr2_send_statechanged((UnkStruct_020b0b84 *)F32_DWCi_QR2Startup(0x10));
    return rc;
}

#pragma thumb reset

#define F32_DWCi_ConnectToAnybodyAsync(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

#pragma thumb on
void DWCi_ConnectToAnybodyAsync(u32 a0, u32 a1, const char *str, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11)
{
    char buf[0x100];
    s32 n;

    if (sMatchState_dwc_match.str != 0) {
        ((void (*)(u32, void *, u32))DWC_Free)(4, sMatchState_dwc_match.str, 0);
        sMatchState_dwc_match.str = 0;
    }
    if (str != 0) {
        n = DWCi_GetDefaultMatchFilter(buf, (const char *)-1, (const char *)0x20, (const char *)3, 3);
        n = sizeof(buf) - n - strlen(data_0210ebe4);
        sMatchState_dwc_match.str = ((void * (*)(u32, u32))DWC_Alloc)(4, n);
        if (sMatchState_dwc_match.str == 0) {
            DWCi_StopMatchingWithError(9, -0x13881);
            return;
        }
        MI_CpuCopy8(str, sMatchState_dwc_match.str, n);
        sMatchState_dwc_match.str[n - 1] = 0;
    }
    ((void (*)(u32, u32, u32, u32))DWCi_InitMatching)(0, a1, a3, a4);
    F32_DWCi_ConnectToAnybodyAsync(0x778) = a5;
    F32_DWCi_ConnectToAnybodyAsync(0x77c) = a6;
    F32_DWCi_ConnectToAnybodyAsync(0x780) = a7;
    F32_DWCi_ConnectToAnybodyAsync(0x784) = a8;
    F32_DWCi_ConnectToAnybodyAsync(0x7b0) = a0;
    DWCi_SetAttemptCallback(a9, (const u8 *)a10, a11);
    DWCi_SetMatchStatus(0x16);
    if (F32_DWCi_ConnectToAnybodyAsync(0x5e0) == 0) {
        F32_DWCi_ConnectToAnybodyAsync(0x5e0) = (u32)ServerBrowserNew(F32_DWCi_ConnectToAnybodyAsync(0x684), F32_DWCi_ConnectToAnybodyAsync(0x684), F32_DWCi_ConnectToAnybodyAsync(0x688), 0, 0x14, 1, 0, (u32)((void (*)(void))DWCi_SBCallback), 0);
    }
    if (F32_DWCi_ConnectToAnybodyAsync(0x5e0) == 0 && DWCi_HandleSBError(5) != 0) {
        return;
    }
    DWCi_SetMatchGPStatus(3);
    if (F32_DWCi_ConnectToAnybodyAsync(0x10) == 0) {
        if (((BOOL (*)(u32))DWCi_QR2Startup)(F32_DWCi_ConnectToAnybodyAsync(0x678)) != 0) {
            return;
        }
    } else {
        ((void (*)(u32))qr2_send_statechanged)(F32_DWCi_ConnectToAnybodyAsync(0x10));
    }
    if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32_DWCi_ConnectToAnybodyAsync(0x678))) != 0) {
        return;
    }
}

#define F32_DWCi_ConnectToFriendsAsync(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_ConnectToFriendsAsync(u32 a0, void *a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4, u32 s5,
                   u32 s6, u32 s7, u32 s8) {
    ((void (*)(u32, u32, u32, u32))DWCi_InitMatching)(1, a3, s0, s1);
    F32_DWCi_ConnectToFriendsAsync(0x780) = s4;
    F32_DWCi_ConnectToFriendsAsync(0x624) = 1;
    F32_DWCi_ConnectToFriendsAsync(0x784) = s5;
    F32_DWCi_ConnectToFriendsAsync(0x778) = s2;
    F32_DWCi_ConnectToFriendsAsync(0x77c) = s3;
    F32_DWCi_ConnectToFriendsAsync(0x7b0) = a0;
    DWCi_SetAttemptCallback(s6, (const u8 *)s7, s8);
    MI_CpuCopy8(a1, (void *)(DWCi_GetMatchCnt() + 0x694), a2);
    F32_DWCi_ConnectToFriendsAsync(0x6d4) = a2;
    if (a2 == 0) {
        DWCi_StopMatchingWithError(10, 0);
        return;
    }
    DWCi_SetMatchStatus(0x16);
    if (F32_DWCi_ConnectToFriendsAsync(0x5e0) == 0) {
        F32_DWCi_ConnectToFriendsAsync(0x5e0) = (u32)ServerBrowserNew(F32_DWCi_ConnectToFriendsAsync(0x684), F32_DWCi_ConnectToFriendsAsync(0x684), F32_DWCi_ConnectToFriendsAsync(0x688), 0, 0x14, 1, 0, (u32)DWCi_SBCallback, 0);
    }
    if (F32_DWCi_ConnectToFriendsAsync(0x5e0) == 0 && DWCi_HandleSBError(5)) {
        return;
    }
    DWCi_SetMatchGPStatus(4);
    if (((BOOL (*)(void))DWCi_HandleGPError_dwc_match)()) {
        return;
    }
    *(u8 *)(DWCi_GetMatchCnt() + 0x14) = 3;
    if (F32_DWCi_ConnectToFriendsAsync(0x10) == 0) {
        if (((s32 (*)(u32))DWCi_QR2Startup)(F32_DWCi_ConnectToFriendsAsync(0x678)) != 0) {
            return;
        }
    } else {
        qr2_send_statechanged((UnkStruct_020b0b84 *)F32_DWCi_ConnectToFriendsAsync(0x10));
    }
    if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32_DWCi_ConnectToFriendsAsync(0x678)))) {
        return;
    }
}

#define F32_DWCi_SetupGameServer(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_SetupGameServer(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4) {
    ((void (*)(u32, u32, u32, u32))DWCi_InitMatching)(2, a1, a2, a3);
    F32_DWCi_SetupGameServer(0x778) = s0;
    F32_DWCi_SetupGameServer(0x77c) = s1;
    F32_DWCi_SetupGameServer(0x7b0) = a0;
    DWCi_SetAttemptCallback(s2, (const u8 *)s3, s4);
    DWCi_SetMatchStatus(0x16);
    DWCi_SetMatchGPStatus(6);
    if (((BOOL (*)(void))DWCi_HandleGPError_dwc_match)()) {
        return;
    }
    DWCi_SetHostState(2);
    F32_DWCi_SetupGameServer(0x7c4) = 1;
    if (F32_DWCi_SetupGameServer(0x10) == 0) {
        if (((s32 (*)(u32))DWCi_QR2Startup)(F32_DWCi_SetupGameServer(0x678)) != 0) {
            return;
        }
    }
    F32_DWCi_SetupGameServer(0x790) = DWCi_GetNewGroupId();
    if (F32_DWCi_SetupGameServer(0x5e0) == 0) {
        F32_DWCi_SetupGameServer(0x5e0) = (u32)ServerBrowserNew(F32_DWCi_SetupGameServer(0x684), F32_DWCi_SetupGameServer(0x684), F32_DWCi_SetupGameServer(0x688), 0, 0x14, 1, 0, (u32)DWCi_SBCallback, 0);
    }
    qr2_send_statechanged((UnkStruct_020b0b84 *)F32_DWCi_SetupGameServer(0x10));
    if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32_DWCi_SetupGameServer(0x678)))) {
        return;
    }
}

#pragma thumb reset

#define U8(o) (*(u8 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))

#pragma thumb on
void DWCi_ConnectToGameServerAsync(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4)
{
    DWCNodeInfo saved;
    DWCNodeInfo peer;
    DWCNodeInfo tmp;
    u8 b;

    if (F32(0x798) != 0) {
        saved = *(DWCNodeInfo *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x554);
        peer = *((DWCNodeInfo * (*)(void))DWCi_NodeInfoList_GetSelf)();
        b = U8(0x62b);
    }
    DWCi_InitMatching(3, 0, (W32ConnCb)a2, a3);
    F32(0x7b0) = a0;
    if (F32(0x798) == 0) {
        ((void (*)(void *, u32, u32))MI_CpuFill8)(&tmp, 0, sizeof(tmp));
        DWCi_ClearNewNodeInfo();
        U8(0x56a) = 0xff;
        F32(0x554) = a1;
    } else {
        *(DWCNodeInfo *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x554) = saved;
        DWCi_NodeInfoList_AddFront((DWCNode *)&peer);
        MI_CpuCopy8(&(*(u32 *)&peer.attemptUserData), ((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x7bc, 4);
        U8(0x62b) = b;
    }
    F32(0x778) = s0;
    F32(0x77c) = s1;
    DWCi_SetAttemptCallback(s2, (const u8 *)s3, s4);
    U8(0x18) = 1;
    F32(0x5dc) = F32(0x678);
    DWCi_SetHostState(1);
    if (F32(0x798) == 0) {
        ((void (*)(u32))DWCi_SetMatchStatus)(0x16);
    }
    if (F32(0x5e0) == 0) {
        F32(0x5e0) = ((u32 (*)(u32, u32, u32, u32, u32, u32, u32, void *, u32))ServerBrowserNew)(F32(0x684), F32(0x684), F32(0x688), 0, 0x14, 1, 0, DWCi_SBCallback, 0);
    }
    if (F32(0x5e0) == 0 && DWCi_HandleSBError(5)) {
        return;
    }
    DWCi_SetMatchGPStatus(5);
    if (((BOOL (*)(void))DWCi_HandleGPError_dwc_match)()) {
        return;
    }
    if (F32(0x10) == 0) {
        if (((s32 (*)(u32))DWCi_QR2Startup)(F32(0x678)) != 0) {
            return;
        }
    } else {
        ((void (*)(u32))qr2_send_statechanged)(F32(0x10));
    }
    if (F32(0x798) == 0) {
        if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32(0x678)))) {
            return;
        }
    } else {
        ((void (*)(u32))qr2_send_statechanged)(F32(0x10));
        ((void (*)(u32))DWCi_SetMatchStatus)(3);
        DWCi_SendResvCommand(a1, 0);
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            return;
        }
    }
}

void DWCi_ProcessQR2(UnkStruct_02092e8c *p) {
    if (p != NULL) {
        qr2_think((s32)p);
        if (p->unkB4 == 0) {
            switch (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->role) {
            case 0:
            case 2:
            case 3:
                ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
                break;
            }
        }
    }
}

#pragma thumb reset

