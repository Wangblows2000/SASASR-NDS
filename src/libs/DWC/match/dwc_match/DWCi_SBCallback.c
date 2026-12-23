#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x15];
    u8 f15;                 /* 0x015 */
    u8 pad16[0x554 - 0x16];
    u32 f554;               /* 0x554 */
    u32 f558;               /* 0x558 */
    u32 f55c;               /* 0x55c */
    u16 f560;               /* 0x560 */
    u16 f562;               /* 0x562 */
    u8 pad564[0x56a - 0x564];
    u8 f56a;                /* 0x56a */
    u8 f56b;                /* 0x56b */
    u8 pad56c[0x5d4 - 0x56c];
    u16 f5d4;               /* 0x5d4 */
    u8 pad5d6[2];
    u32 f5d8;               /* 0x5d8 */
    u8 pad5dc[0x5e4 - 0x5dc];
    u32 f5e4;               /* 0x5e4 */
    u64 f5e8;               /* 0x5e8 */
    u64 f5f0;               /* 0x5f0 */
    u8 pad5f8[0x61c - 0x5f8];
    s32 f61c;               /* 0x61c */
    u8 pad620[0x678 - 0x620];
    u32 f678;               /* 0x678 */
    u32 f67c;               /* 0x67c */
    u8 pad680[0x770 - 0x680];
    u32 f770;               /* 0x770 */
    u32 f774;               /* 0x774 */
    u32 f778;               /* 0x778 */
    u32 f77c;               /* 0x77c */
    u8 pad780[0x7b8 - 0x780];
    u32 f7b8;               /* 0x7b8 */
    u8 f7bc[4];             /* 0x7bc */
    u32 f7c0;               /* 0x7c0 */
} Ctl_02097f80;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u16 fc;
    u16 fe;
    u8 pad10[6];
    u8 f16;
    u8 f17;
    u8 pad18[0x24 - 0x18];
    u8 f24[4];
} Info_02097f80;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} Glob_02097f80;

extern Glob_02097f80 sMatchState_dwc_match;
extern char data_0210ec44[];
extern char data_0210ed44[];
extern char data_0210ed10[];

Ctl_02097f80 *DWCi_GetMatchCnt(void);
u64 OS_GetTick(void);
void DWCi_OnSBServerAdded(void *a);
s32 ServerBrowserCount(void *list);
void *ServerBrowserGetServer(void *list, s32 i);
BOOL DWCi_CheckServerKeys(void *srv);
void ServerBrowserRemoveServer(void *list, void *srv);
u32 SBServerGetPublicInetAddress(void *srv);
u16 SBServerGetPublicQueryPort(void *srv);
u32 SBServerGetPrivateInetAddress(void *srv);
u16 SBServerGetPrivateQueryPort(void *srv);
u8 SBServerHasPrivateAddress(void *srv);
s32 SBServerGetIntValue(void *srv, const char *key, s32 def);
void MI_CpuFill8(void *dst, u32 v, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void DWCi_NodeInfoList_AddFront(Info_02097f80 *info);
void DWCi_StartMatching(void);
u8 DWCi_NodeInfoList_GetFreeAid(void);
BOOL DWCi_EvaluateServers(s32 a);
void DWCi_RandomizeServers(void);
void DWCi_ClearNewNodeInfo(void);
void DWCi_StartReservation(u32 a);
void DWCi_CancelReservation(u32 a);
s32 DWCi_HandleMatchCommandError(void);
void DWCi_SetMatchStatus(s32 a);
void DWCi_SendResvCommandToFriend(s32 a, s32 b, u32 c);
void DWCi_StartNatNegotiation(s32 a, s32 b, void *c);
void DWCi_HandleNNError(void);
u32 DWCi_GetTopologyType(void);
void DWCi_ConnectToGameServerAsync(u32 a, s32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void *h, u32 i);

void DWCi_SBCallback(void *list, s32 state, void *arg) {
    Info_02097f80 info;
    Ctl_02097f80 *c;
    void *srv;
    s32 n;
    void *sel;
    s32 i;
    s32 best;
    s32 v;
    u32 a;
    s32 b;
    u64 t;

    sMatchState_dwc_match.f14++;
    if (DWCi_GetMatchCnt()->f5f0 != 0) {
        if ((u32)(state - 4) <= 1) {
            DWCi_GetMatchCnt()->f5f0 = 0;
        } else {
            t = OS_GetTick();
            DWCi_GetMatchCnt()->f5f0 = t + 0xefb5f7;
        }
    }
    switch (state) {
    case 0:
        DWCi_OnSBServerAdded(arg);
        break;
    case 4:
        DWCi_GetMatchCnt()->f5f0 = 0;
        for (i = 0; i < ServerBrowserCount(list); i++) {
            arg = ServerBrowserGetServer(list, i);
            if (!DWCi_CheckServerKeys(arg)) {
                ServerBrowserRemoveServer(list, arg);
                i--;
            }
        }
        switch (DWCi_GetMatchCnt()->f61c) {
        case 0x16:
            for (i = 0; i < ServerBrowserCount(list); i++) {
                arg = ServerBrowserGetServer(list, i);
                if (DWCi_GetMatchCnt()->f5d8 != 0 && DWCi_GetMatchCnt()->f5d8 == SBServerGetPublicInetAddress(arg) &&
                    DWCi_GetMatchCnt()->f5d4 != 0 && DWCi_GetMatchCnt()->f5d4 == SBServerGetPublicQueryPort(arg))
                    break;
            }
            if (i < ServerBrowserCount(list)) {
                MI_CpuFill8(&info, 0, sizeof(info));
                info.f0 = DWCi_GetMatchCnt()->f678;
                info.f16 = 0xff;
                info.f4 = DWCi_GetMatchCnt()->f5d8;
                info.fc = DWCi_GetMatchCnt()->f5d4;
                info.f8 = SBServerGetPrivateInetAddress(arg);
                info.fe = SBServerGetPrivateQueryPort(arg);
                info.f17 = SBServerHasPrivateAddress(arg);
                MI_CpuCopy8(DWCi_GetMatchCnt()->f7bc, info.f24, 4);
                if (DWCi_GetMatchCnt()->f15 == 0) {
                    DWCi_NodeInfoList_AddFront(&info);
                    DWCi_StartMatching();
                } else if (DWCi_GetMatchCnt()->f15 == 1) {
                    DWCi_NodeInfoList_AddFront(&info);
                    DWCi_StartMatching();
                } else if (DWCi_GetMatchCnt()->f15 == 2) {
                    info.f16 = DWCi_NodeInfoList_GetFreeAid();
                    DWCi_NodeInfoList_AddFront(&info);
                    DWCi_StartMatching();
                } else if (DWCi_GetMatchCnt()->f15 == 3) {
                    DWCi_NodeInfoList_AddFront(&info);
                    DWCi_StartMatching();
                }
            } else {
                DWCi_GetMatchCnt()->f5e4 = 2;
                t = OS_GetTick();
                DWCi_GetMatchCnt()->f5e8 = t;
            }
            break;
        case 2:
            DWCi_EvaluateServers(1);
            DWCi_RandomizeServers();
            if (ServerBrowserCount(list) != 0) {
                srv = ServerBrowserGetServer(list, 0);
                DWCi_ClearNewNodeInfo();
                DWCi_GetMatchCnt()->f554 = SBServerGetIntValue(srv, data_0210ec44, 0);
                DWCi_GetMatchCnt()->f56a = 0xff;
                DWCi_GetMatchCnt()->f558 = SBServerGetPublicInetAddress(srv);
                DWCi_GetMatchCnt()->f560 = SBServerGetPublicQueryPort(srv);
                DWCi_GetMatchCnt()->f55c = SBServerGetPrivateInetAddress(srv);
                DWCi_GetMatchCnt()->f562 = SBServerGetPrivateQueryPort(srv);
                DWCi_GetMatchCnt()->f56b = SBServerHasPrivateAddress(srv);
                DWCi_StartReservation(DWCi_GetMatchCnt()->f554);
            } else {
                DWCi_GetMatchCnt()->f5e4 = 2;
                t = OS_GetTick();
                DWCi_GetMatchCnt()->f5e8 = t;
                DWCi_ClearNewNodeInfo();
            }
            break;
        case 4:
            while (ServerBrowserCount(list) != 0) {
                arg = ServerBrowserGetServer(list, 0);
                if (SBServerGetPublicInetAddress(arg) == DWCi_GetMatchCnt()->f558 &&
                    SBServerGetPublicQueryPort(arg) == DWCi_GetMatchCnt()->f560)
                    break;
                ServerBrowserRemoveServer(list, arg);
            }
            if (ServerBrowserCount(list) != 0) {
                i = 0;
                v = SBServerGetIntValue(ServerBrowserGetServer(list, 0), data_0210ec44, 0);
                if (DWCi_GetMatchCnt()->f15 == 1) {
                    DWCi_GetMatchCnt();
                    if (v != DWCi_GetMatchCnt()->f67c || !DWCi_EvaluateServers(i)) {
                        DWCi_CancelReservation(DWCi_GetMatchCnt()->f67c);
                        if (DWCi_HandleMatchCommandError() == 0) {
                            DWCi_SetMatchStatus(3);
                            DWCi_ClearNewNodeInfo();
                            DWCi_SendResvCommandToFriend(0, 0, DWCi_GetMatchCnt()->f67c);
                            DWCi_HandleMatchCommandError();
                        }
                        break;
                    }
                }
                DWCi_SetMatchStatus(5);
                ServerBrowserGetServer(list, 0);
                DWCi_StartNatNegotiation(0, 0, &DWCi_GetMatchCnt()->f554);
                DWCi_HandleNNError();
            } else {
                DWCi_GetMatchCnt()->f5e4 = 2;
                t = OS_GetTick();
                DWCi_GetMatchCnt()->f5e8 = t;
            }
            break;
        case 0xc:
            n = ServerBrowserCount(list);
            if (n != 0) {
                if (n > 1) {
                    best = -1;
                    for (i = 0; i < n; i++) {
                        srv = ServerBrowserGetServer(list, i);
                        v = SBServerGetIntValue(srv, data_0210ed44, -1);
                        if (best < v) {
                            sel = srv;
                            best = v;
                        }
                    }
                } else {
                    sel = ServerBrowserGetServer(list, 0);
                }
                DWCi_ClearNewNodeInfo();
                i = 0;
                DWCi_GetMatchCnt()->f554 = SBServerGetIntValue(sel, data_0210ec44, 0);
                DWCi_GetMatchCnt()->f56a = 0xff;
                DWCi_GetMatchCnt()->f558 = SBServerGetPublicInetAddress(sel);
                DWCi_GetMatchCnt()->f560 = SBServerGetPublicQueryPort(sel);
                DWCi_GetMatchCnt()->f55c = SBServerGetPrivateInetAddress(sel);
                DWCi_GetMatchCnt()->f562 = SBServerGetPrivateQueryPort(sel);
                DWCi_GetMatchCnt()->f56b = SBServerHasPrivateAddress(sel);
                DWCi_GetMatchCnt()->f15 = SBServerGetIntValue(sel, data_0210ed10, i - 1);
                a = DWCi_GetTopologyType();
                b = SBServerGetIntValue(sel, data_0210ec44, 0);
                DWCi_ConnectToGameServerAsync(a, b, DWCi_GetMatchCnt()->f770, DWCi_GetMatchCnt()->f774, DWCi_GetMatchCnt()->f778,
                              DWCi_GetMatchCnt()->f77c, DWCi_GetMatchCnt()->f7b8, DWCi_GetMatchCnt()->f7bc,
                              DWCi_GetMatchCnt()->f7c0);
            } else {
                DWCi_GetMatchCnt()->f5e4 = 2;
                t = OS_GetTick();
                DWCi_GetMatchCnt()->f5e8 = t;
            }
            break;
        }
        break;
    case 5:
        break;
    }
    sMatchState_dwc_match.f14--;
}

#pragma thumb reset
