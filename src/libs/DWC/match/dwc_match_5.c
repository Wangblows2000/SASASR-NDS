#include <nitro/types.h>
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/common/dwc_common.h"
#include "libs/DWC/main/dwc_main.h"
#include "libs/DWC/transport/dwc_transport.h"
#include "libs/GameSpy/gp/gp.h"
#include "libs/GameSpy/gt2/gt2Main.h"
#include "libs/GameSpy/gt2/gt2Utility.h"
#include "libs/GameSpy/natneg/natneg.h"
#include "libs/GameSpy/qr2/qr2.h"
#include "libs/GameSpy/qr2/qr2regkeys.h"
#include "libs/GameSpy/serverbrowsing/sb_serverbrowsing.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct UnkEnt_02099bbc UnkEnt_02099bbc;
typedef struct UnkHdr_02098a00 UnkHdr_02098a00;
typedef struct UnkHdr_02098a70 UnkHdr_02098a70;
typedef struct W33Obj W33Obj;

typedef void (*W33Cb)(s32, s32, u32);

struct W33Obj {
    u8 pad0[0x10];
    u32 unk10;          /* 0x10 */
    u8 unk14;           /* 0x14 */
    u8 unk15;           /* 0x15 */
    u8 pad16[0x1c - 0x16];
    u32 unk1C;          /* 0x1c */
    u8 pad20[0x2c - 0x20];
    s32 unk2C;          /* 0x2c */
    u8 pad30[4];
    W33Cb unk34;        /* 0x34 */
    u32 unk38;          /* 0x38 */
    u8 pad3C[0x48 - 0x3c];
    u32 unk48;          /* 0x48 */
    u8 pad4C[4];
    s32 count;          /* 0x50 */
    W33Ent tab[32];     /* 0x54 */
    u8 pad554[0x7d4 - 0x554];
    u32 unk7D4;         /* 0x7d4 */
};

struct UnkHdr_02098a00 {
    u8 magic[4];
    u32 unk4;
    u8 unk8;
    u8 unk9;
    u16 unkA;
    u32 unkC;
    u32 unk10;
};

struct UnkHdr_02098a70 {
    u8 magic[4];
    u32 unk4;
    u8 unk8;
    u8 unk9;
    u16 unkA;
    u32 unkC;
    u32 unk10;
};

struct UnkEnt_02099bbc {
    u32 w[10];
};

#pragma thumb on

void DWCi_QR2PlayerKeyCallback(void) {
}

void DWCi_QR2TeamKeyCallback(void) {
}

void DWCi_QR2KeyListCallback(s32 type, void *p) {
    s32 i;
    switch (type) {
    case 0:
        qr2_keybuffer_add(p, 8);
        qr2_keybuffer_add(p, 10);
        qr2_keybuffer_add(p, 0x32);
        qr2_keybuffer_add(p, 0x33);
        qr2_keybuffer_add(p, 0x34);
        qr2_keybuffer_add(p, 0x35);
        qr2_keybuffer_add(p, 0x36);
        qr2_keybuffer_add(p, 0x37);
        qr2_keybuffer_add(p, 0x38);
        for (i = 0; i < 0x9a; i++) {
            if (sGameMatchKeys_dwc_match[i].unk0 != 0) {
                qr2_keybuffer_add(p, sGameMatchKeys_dwc_match[i].unk0);
            }
        }
        break;
    case 1:
        break;
    case 2:
        break;
    }
}

s32 DWCi_QR2CountCallback(void) {
    return 0;
}

void DWCi_QR2AddErrorCallback(void) {
    ((s32 (*)())DWCi_HandleQR2Error)();
}

void DWCi_QR2PublicAddrCallback(s32 p0, s32 p1) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u32 *)((u8 *)t0 + 0x5d8) = p0;
    s32 t1 = DWCi_GetMatchCnt();
    *(u16 *)((u8 *)t1 + 0x5d4) = p1;
}

void DWCi_QR2NatnegCallback(u32 id) {
    W32Obj *o;
    if (!DWC_IsServerMyself() && ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk57C.unk0 != 0) {
        return;
    }
    if (((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk61C == 1) {
        if (!DWCi_IsFullmeshTopology()) {
            return;
        }
        DWCi_SetMatchStatus(5);
    } else if (((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk61C != 5 && ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk61C != 0xe) {
        return;
    }
    if (id == ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk5FC) {
        ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk5F8++;
    } else {
        ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk5F8 = 0;
        ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk5FC = id;
    }
    o = ((W32Obj * (*)(void))DWCi_GetMatchCnt)();
    o->unk600 = 0;
    o->unk604 = 0;
    if (DWCi_HandleNNError(DWCi_StartNatNegotiation(1, id, (DWCNode *)&((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk554)) == 0) {
        ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk6D8 = 0xff;
    }
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_ProcessGT2MatchCommand(const u8 *buf, s32 len) {
    UnkHdr_02098a00 h;
    u32 data[0x20];
    if (DWC_GetState() == 4 ||
        (DWC_GetState() == 5 && (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->role == 2 || ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->role == 3))) {
        MI_CpuCopy8(buf, &h, 0x14);
        h.unk10 = *(volatile u32 *)&h.unk10;
        if (h.unk4 == 0x5a && len == h.unk9 + 0x14) {
            MI_CpuCopy8(buf + 0x14, data, h.unk9);
            DWCi_ProcessRecvMatchCommand(h.unk8, h.unk10, h.unkC, h.unkA, data, h.unk9 >> 2);
        }
    }
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_QR2ClientMsgCallback(const u8 *buf, s32 len) {
    s32 off = 0;
    const u8 *p;
    UnkHdr_02098a70 h;
    u32 data[0x20];
    if (DWC_GetState() == 4 ||
        (DWC_GetState() == 5 && (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->role == 2 || ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->role == 3))) {
        if (len >= 0x14) {
            p = buf;
            p += 0x14;
            do {
                MI_CpuCopy8(buf, &h, 0x14);
                h.unk10 = *(volatile u32 *)&h.unk10;
                if (strncmp((const char *)&h, data_0210ed28, 4) != 0) {
                    break;
                }
                if (h.unk4 != 0x5a) {
                    break;
                }
                MI_CpuCopy8(p, data, h.unk9);
                if (!DWCi_ProcessRecvMatchCommand(h.unk8, h.unk10, h.unkC, h.unkA, data, h.unk9 >> 2)) {
                    break;
                }
                off += h.unk9 + 0x14;
            } while (off + 0x14 <= len);
        }
    }
}

void DWCi_NNProgressCallback(void) {
}

#define F32(o) (*(u32 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))
#define F16(o) (*(u16 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))
#define F8(o) (*(u8 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))
#define F64(o) (*(u64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))

void DWCi_NNCompletedCallback(s32 a, u32 b, UnkAddr_02098b0c *addr, DWCNNInfo *req) {
    char buf[0x18];
    u64 now;
    s32 ret;
    u8 *w;
    char *url;
    u16 port;

    if ((F32(0x61c) != 5 && F32(0x61c) != 0xe) || req == NULL) {
        return;
    }
    if (a == 0) {
        req->cookie = 0;
        if (req->isServer != 0) {
            F32(0x564) = addr->unk4;
            port = addr->unk2;
            F16(0x568) = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
            F8(0x5f8) = 0;
            F32(0x5fc) = 0;
            F64(0x600) = 0;
            DWCi_SetMatchStatus(F32(0x61c) == 0xe ? 0xf : 6);
            F8(0xc) = 0;
            DWCi_GetGT2ConnectMessage((s32)buf, 0x18);
            w = ((u8 * (*)(void))DWCi_GetMatchCnt)();
            url = gt2AddressToString(F32(0x564), F16(0x568), NULL);
            ret = gt2Connect((void *)**(u32 **)(w + 4), NULL, url, (s32)buf, -1, 0x1388, F32(8), 0);
            if (F32(0x5a4) != 0 && ret != 0) {
                DWCi_NodeInfoList_GetByProfileId(F32(0x554))->unk18++;
                DWCi_StopMeshMaking();
                DWCi_SetMatchStatus(1);
                return;
            }
            if (ret == 1) {
                DWCi_HandleGT2Error_dwc_match(ret);
                return;
            }
            if (ret == 0) {
                goto end;
            }
            if (((BOOL (*)(u32))DWCi_CancelPreConnectedServerProcess)(F32(0x554))) {
                return;
            }
            return;
        }
        if (addr != NULL) {
            F32(0x564) = addr->unk4;
            port = addr->unk2;
            F16(0x568) = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
        }
        now = OS_GetTick();
        F64(0x608) = now;
        DWCi_SetMatchStatus(6);
        return;
    }
    if (req->cookie == 0) {
        return;
    }
    if (F32(0x5a4) != 0) {
        DWCi_NodeInfoList_GetByProfileId(F32(0x554))->unk18++;
        DWCi_StopMeshMaking();
        DWCi_SetMatchStatus(1);
        return;
    }
    ret = DWCi_HandleNNResult(a);
    if (ret != 2 && ret != 1 && ret != 3) {
        return;
    }
    if (req->isServer == 0) {
        if (ret == 1 || ret == 3 || (ret == 2 && req->retryCount >= 1)) {
            req->cookie = 0;
            if (DWCi_ProcessNNFailure(0)) {
                if (((BOOL (*)(u32))DWCi_CancelPreConnectedClientProcess)(F32(0x554))) {
                    return;
                }
            }
            return;
        }
        req->retryCount++;
        DWCi_DoNatNegotiationAsync(req);
        if (((BOOL (*)(void))DWCi_HandleNNError)()) {
            return;
        }
        return;
    }
    now = OS_GetTick();
    F64(0x600) = now;
    if (ret == 1 || ret == 3 || (ret == 2 && F8(0x5f8) >= 1)) {
        req->cookie = 0;
        if (F8(0x15) == 3 || F8(0x15) == 2) {
            if (!DWCi_ProcessNNFailure(1)) {
                return;
            }
        } else if (!DWCi_ProcessNNFailure(0)) {
            return;
        }
        F8(0x5f8) = 0;
        F32(0x5fc) = 0;
        F64(0x600) = 0;
        if (((BOOL (*)(u32))DWCi_CancelPreConnectedServerProcess)(F32(0x554))) {
            return;
        }
    }
end:;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

BOOL DWCi_ProcessNNFailure(BOOL ok) {
    if (ok) {
        return TRUE;
    }
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType != 3) {
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nnFailureCount++;
    }
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType == 3 || ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isRejoining != 0 || ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nnFailureCount >= 5) {
        DWCi_StopMatchingWithError(6, -20 - 86400);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

BOOL DWCi_SendNewHostPolling(void) {
    s32 n;
    s32 i;
    DWCMatchSynNode *p;
    u32 tmp;
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
    n = DWCi_NodeInfoList_GetCount();
    for (i = 1; i < n; i++) {
        p = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByIndex(i);
        tmp = DWC_GetAIDBitmap();
        DWCi_SendMatchCommand((((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->migrateAckBitmap & (1 << p->attemptUserData[2])) ? 0x55 : 0x52, p->aidAndPrivate, p->profileId, (*(u16 *)&p->localIp), &tmp, 1);
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            return FALSE;
        }
    }
    DWCi_ResetPolling();
    return TRUE;
}

s32 DWCi_IsSelfHost(void) {
    s32 t0 = DWCi_NodeInfoList_GetByIndex(0);
    s32 v1 = 0;
    if (t0 != 0) {
        s32 t2 = DWCi_GetMatchCnt();
        s32 v3 = v1;
        if (*(u32 *)t0 == *(u32 *)((u8 *)t2 + 0x678)) {
            v3 = 1;
        }
        v1 = v3;
    }
    return v1;
}

s32 DWCi_GetNewGroupId(void) {
    s32 t0 = DWCi_GetMatchCnt();
    s32 t1 = DWCi_GetMathRand32(0x989680);
    return ((*(u32 *)((u8 *)t0 + 0x678) + t1) + 0x5f5e100);
}

void DWCi_SetAttemptCallback(u32 a, const u8 *src, u32 c) {
    u8 *d;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk7B8 = a;
    if (src != NULL) {
        d = ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk7BC.b;
        d[0] = src[0];
        d[1] = src[1];
        d[2] = src[2];
        d[3] = src[3];
    } else {
        d = ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk7BC.b;
        d[0] = 0;
        d[1] = 0;
        d[2] = 0;
        d[3] = 0;
    }
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk7C0 = c;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_ChangeToServer(BOOL flag) {
    s32 st;
    if (flag) {
        DWCMatchControl *o = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
        o->groupId = DWCi_GetNewGroupId();
        ((DWCNodeInfo * (*)(void))DWCi_NodeInfoList_GetSelf)()->aid = 0;
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isUnlocked = 1;
    }
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->role = 2;
    DWCi_SetMatchStatus(0xd);
    DWCi_SetHostState(2);
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->reservingProfileId = 0;
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isReserving = 0;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType == 0) {
        st = 3;
    } else if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType == 1) {
        st = 4;
    } else {
        st = 6;
    }
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType == 3) {
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType = 2;
    }
    DWCi_HandleGPError_dwc_match(((s32 (*)(s32))DWCi_SetMatchGPStatus)(st));
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->requestedProfileId = 0;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_StartReservation(void) {
    DWCMatchControl *a;
    DWCMatchControl *b;
    DWCMatchControl *c;
    DWCMatchControl *d;
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->role = 3;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->serverBrowser == NULL) {
        a = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
        b = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
        c = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
        d = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
        a->serverBrowser = ServerBrowserNew((u32)b->gameName, (u32)c->gameName, (u32)d->secretKey, 0, 0x14, 1, 0, (u32)DWCi_SBCallback, 0);
    }
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->serverBrowser == NULL && DWCi_HandleSBError(5)) {
        return;
    }
    DWCi_SetMatchStatus(3);
    DWCi_SendResvCommand(((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->peer.profileId, 0);
    if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
        return;
    }
}

void DWCi_GetNumConnectionHost(void) {
    DWC_GetNumConnectionHost();
}

s32 DWCi_SendAidBitmapToClients(BOOL a0) {
    u32 buf[3];
    s32 i;
    u64 v;
    u8 *p;
    if (!DWC_IsServerMyself()) {
        return 1;
    }
    if (F32(0x61c) == 0x13 || F32(0x61c) == 0x14) {
        return 1;
    }
    if (a0 || _ll_udiv((OS_GetTick() - *(u64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x7a0)) << 6, 0x82ea) > 15000) {
        buf[0] = F32(0x678);
        buf[1] = DWC_GetAIDBitmap();
        buf[2] = F32(0x7c8);
        for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
            DWCMatchSynNode *e = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByIndex(i);
            if (e != ((DWCMatchSynNode * (*)(void))DWCi_NodeInfoList_GetSelf)()) {
                DWCi_SendMatchCommand(0x83, e->aidAndPrivate, e->profileId, (*(u16 *)&e->localIp), buf, 3);
                if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                    return -1;
                }
            }
        }
        v = OS_GetTick();
        p = ((u8 * (*)(void))DWCi_GetMatchCnt)();
        *(u32 *)(p + 0x7a0) = (u32)v;
        *(u32 *)(p + 0x7a4) = (u32)(v >> 32);
    }
    return 1;
}

#define F32_DWCi_UpdateSuspendBitmap(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_UpdateSuspendBitmap(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_UpdateSuspendBitmap(u32 a0, u32 a1, u32 a2) {
    u32 buf[4];
    s32 n = 0;
    DWCMatchSynNode *self = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByIndex(0);
    u32 mask = F32_DWCi_UpdateSuspendBitmap(0x1c);
    DWCMatchSynNode *e;
    BOOL flag;
    BOOL r;
    s32 i;
    if (a1 != 0) {
        F32_DWCi_UpdateSuspendBitmap(0x1c) |= 1 << a0;
    } else {
        F32_DWCi_UpdateSuspendBitmap(0x1c) &= ~(1 << a0);
    }
    if (mask != F32_DWCi_UpdateSuspendBitmap(0x1c)) {
        DWCi_SetMatchGPStatus(-1);
    }
    mask = F32_DWCi_UpdateSuspendBitmap(0x1c);
    if (!DWCi_IsOwnSuspendValid()) {
        mask &= ~(1 << DWC_GetMyAID());
    }
    r = DWC_GetSuspendMatch();
    flag = TRUE;
    if (!(a1 != 0 && r) && (a1 != 0 || r)) {
        flag = FALSE;
    }
    if (a2 == 1) {
        e = ((DWCMatchSynNode * (*)(u32))DWCi_NodeInfoList_GetByAid)(a0);
        buf[0] = F32_DWCi_UpdateSuspendBitmap(0x678);
        buf[1] = 1;
        n += 2;
        if (flag && F8_DWCi_UpdateSuspendBitmap(0x30) != 0) {
            buf[n++] = a1;
            buf[n++] = mask;
        }
        DWCi_SendMatchCommand(0x82, e->aidAndPrivate, e->profileId, (*(u16 *)&e->localIp), buf, n);
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            return FALSE;
        }
    }
    if (flag && F8_DWCi_UpdateSuspendBitmap(0x30) != 1) {
        F8_DWCi_UpdateSuspendBitmap(0x30) = 1;
        buf[0] = F32_DWCi_UpdateSuspendBitmap(0x678);
        buf[1] = 1;
        buf[2] = a1;
        buf[3] = mask;
        for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
            DWCMatchSynNode *e = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByIndex(i);
            if (e != self) {
                DWCi_SendMatchCommand(0x82, e->aidAndPrivate, e->profileId, (*(u16 *)&e->localIp), buf, 4);
                if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                    return FALSE;
                }
            }
        }
    }
    return TRUE;
}

#define F32_DWCi_StartMatching(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_StartMatching(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_StartMatching(void) {
    BOOL ret;
    if (F32_DWCi_StartMatching(0x5e0) != 0) {
        ServerBrowserClear(F32_DWCi_StartMatching(0x5e0));
    }
    if (F32_DWCi_StartMatching(0x798) != 0) {
        DWCi_SetMatchStatus(0xc);
    } else if (F8_DWCi_StartMatching(0x15) == 0) {
        DWCi_SetMatchStatus(2);
    } else if (F8_DWCi_StartMatching(0x15) == 1) {
        DWCi_SetMatchStatus(3);
        DWCi_SendResvCommandToFriend(0, 1, 0);
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            ret = FALSE;
        } else {
            ret = TRUE;
        }
        return ret;
    } else if (F8_DWCi_StartMatching(0x15) == 2) {
        DWCi_SetMatchStatus(0xd);
        F8_DWCi_StartMatching(0xd) = 1;
        return TRUE;
    } else if (F8_DWCi_StartMatching(0x15) == 3) {
        if (gpIsBuddy((u8 **)F32_DWCi_StartMatching(0), F32_DWCi_StartMatching(0x554))) {
            DWCi_SetMatchStatus(3);
            DWCi_SendResvCommand(F32_DWCi_StartMatching(0x554), 0);
            if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                return FALSE;
            }
        }
        return TRUE;
    }
    F32_DWCi_StartMatching(0x67c) = 0;
    ret = FALSE;
    if (!DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32_DWCi_StartMatching(0x67c)))) {
        ret = TRUE;
    }
    return ret;
}

void DWCi_InitSuspendRequest(u32 a, u32 b, u32 c) {
    W32Obj *o;
    u64 t;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk30 = 0;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk2C = a;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk34 = b;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk38 = c;
    o = ((W32Obj * (*)(void))DWCi_GetMatchCnt)();
    o->unk20 = 0;
    o->unk24 = 0;
    t = OS_GetTick();
    *(u64 *)((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk3C = t;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk48 = 1;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

BOOL DWCi_RequestSuspendMatchAsync(u32 a, u32 b, u32 c) {
    if (DWCi_IsError() || ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)() == NULL || !DWCi_GetHostState() ||
        (DWC_GetState() != 4 && DWC_GetState() != 5) || !DWCi_GetHostState() ||
        (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->state != 0xd && ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->state != 1) || b == 0 ||
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isEstablished == 0) {
        return FALSE;
    }
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isSuspendRunning != 0) {
        return FALSE;
    }
    if (a != ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->suspendRequest) {
        DWCi_InitSuspendRequest(a, b, c);
    }
    return TRUE;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

BOOL DWCi_ProcessSuspendRequest(void) {
    DWCMatchCommandPacket *x;
    DWCMatchCommandPacket *y;
    DWCMatchCommandPacket *z;
    u32 v;
    s32 r;
    if (((DWCMatchCommandPacket * (*)(void))DWCi_GetMatchCnt)()->data[13] == 0) {
        return FALSE;
    }
    if (((DWCMatchCommandPacket * (*)(void))DWCi_GetMatchCnt)()->data[12] != 0) {
        x = ((DWCMatchCommandPacket * (*)(void))DWCi_GetMatchCnt)();
        y = ((DWCMatchCommandPacket * (*)(void))DWCi_GetMatchCnt)();
        z = ((DWCMatchCommandPacket * (*)(void))DWCi_GetMatchCnt)();
        DWCi_InitSuspendRequest(x->data[6], y->data[8], z->data[9]);
        ((DWCMatchCommandPacket * (*)(void))DWCi_GetMatchCnt)()->data[12] = 0;
    }
    v = ((DWCMatchCommandPacket * (*)(void))DWCi_GetMatchCnt)()->data[6];
    if (v == 0xff) {
        return FALSE;
    }
    r = DWC_GetSuspendMatch();
    if ((v != 0 && r != 0) || (v == 0 && r == 0)) {
        DWCi_CallSuspendCallback(0);
        return TRUE;
    }
    DWCi_SendSuspendRequest(v);
    return TRUE;
}

BOOL DWCi_SendSuspendRequest(u32 a0) {
    u32 buf[4];
    u64 now;
    if (DWCi_GetHostState() == 2) {
        return DWCi_UpdateSuspendBitmap(((DWCMatchSynNode * (*)(void))DWCi_NodeInfoList_GetSelf)()->attemptUserData[2], a0, 0);
    }
    if (F32(0x61c) != 1) {
        return TRUE;
    }
    if (F8(0x30) != 0) {
        u8 *p;
        u8 *q;
        now = OS_GetTick();
        p = ((u8 * (*)(void))DWCi_GetMatchCnt)();
        q = ((u8 * (*)(void))DWCi_GetMatchCnt)();
        if (_ll_udiv((now - *(u64 *)(p + 0x20)) << 6, 0x82ea) < *(u64 *)(q + 0x7cc)) {
            return TRUE;
        }
    }
    if (_ll_udiv((OS_GetTick() - *(u64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x20)) << 6, 0x82ea) > 3000) {
        DWCMatchSynNode *me = ((DWCMatchSynNode * (*)(void))DWCi_NodeInfoList_GetSelf)();
        DWCMatchSynNode *e = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByIndex(0);
        buf[0] = F32(0x678);
        buf[1] = 0;
        buf[2] = a0;
        buf[3] = me->attemptUserData[2];
        DWCi_SendMatchCommand(0x82, e->aidAndPrivate, e->profileId, (*(u16 *)&e->localIp), buf, 4);
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            return FALSE;
        }
        now = OS_GetTick();
        *(u64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x20) = now;
        *(u64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x7cc) = 3000;
    }
    return TRUE;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

BOOL DWCi_IsOwnSuspendValid(void) {
    if (DWC_IsServerMyself()) {
        if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->state == 0xd || ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->state == 0x16) {
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}

s32 DWCi_IsServerDownStatus(void) {
    s32 t0 = DWCi_GetMatchCnt();
    if ((u32)(*(u32 *)((u8 *)t0 + 0x61c) - 0x9) <= (u32)2) {
        return 1;
    }
    return 0;
}

void DWCi_SetMatchCnt(u32 a) {
    (*(DWCMatchWork *)&sMatchState_dwc_match).control = (DWCMatchControl *)a;
    (*(DWCMatchWork *)&sMatchState_dwc_match).statusChangeTick = OS_GetTick();
}

s32 DWCi_GetMatchCnt(void) {
    return *(u32 *)((u8 *)((u8 *)&sMatchState_dwc_match) + 0x4);
}

void DWCi_SetMatchStatus(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sMatchState_dwc_match) + 0x4) + 0x61c);
    if (t0 != (s32)p0) {
        ((s32 (*)())DWCi_OnMatchStatusChange)(t0, p0);
    }
    *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sMatchState_dwc_match) + 0x4) + 0x61c) = p0;
}

void DWCi_SetHostState(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sMatchState_dwc_match) + 0x4);
    *(u8 *)((u8 *)t0 + 0x16) = p0;
    s32 t1 = ((s32 (*)())DWCi_GetMatchCnt)(p0, t0);
    s32 t2 = *(u32 *)((u8 *)t1 + 0x10);
    if (t2 != 0) {
        s32 t3 = ((s32 (*)())DWCi_GetMatchCnt)(t2);
        qr2_send_statechanged((UnkStruct_020b0b84 *)*(u32 *)((u8 *)t3 + 0x10));
    }
}

s32 DWCi_GetHostState(void) {
    s32 t0 = DWCi_GetMatchCnt();
    return *(u8 *)((u8 *)t0 + 0x16);
}

s32 DWCi_CanMigrateHost(void) {
    s32 t0 = DWCi_GetMatchCnt();
    if (*(u32 *)((u8 *)t0 + 0x7b0) != 1) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_ResetAllLastRecvTicks(void) {
    s32 i;
    for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
        DWCi_ResetLastRecvTick(((DWCMatchSynNode * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i)->attemptUserData[2]);
    }
}

void DWCi_NodeInfoList_Clear(void) {
    s32 t0 = DWCi_GetMatchCnt();
    MI_CpuFill8((void *)(t0 + 0x50), 0, 0x504);
}

s32 DWCi_NodeInfoList_GetCount(void) {
    s32 t0 = DWCi_GetMatchCnt();
    return *(u32 *)((u8 *)t0 + 0x50);
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

BOOL DWCi_NodeInfoList_AddFront(DWCNode *e) {
    s32 i;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount == 32) {
        return FALSE;
    }
    for (i = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount; i > 0; i--) {
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes[i] = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes[(u32)(i - 1)];
    }
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes[0] = *e;
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount++;
    return TRUE;
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

BOOL DWCi_NodeInfoList_AddBack(DWCNode *e) {
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount == 32) {
        return FALSE;
    }
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes[((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount] = *e;
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount++;
    return TRUE;
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

BOOL DWCi_NodeInfoList_RemoveByAid(u8 aid) {
    s32 i;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount == 0) {
        return FALSE;
    }
    for (i = 0; i < ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount; i++) {
        if (aid == ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes[i].aid) {
            break;
        }
    }
    if (i == ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount) {
        return FALSE;
    }
    for (; i < ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount - 1; i++) {
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes[i] = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes[(u32)(i + 1)];
    }
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount--;
    return TRUE;
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

BOOL DWCi_NodeInfoList_RemoveByProfileId(u32 key) {
    s32 i;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount == 0) {
        return FALSE;
    }
    for (i = 0; i < ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount; i++) {
        if (key == ((W33Ent *)&((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes)[i].unk0) {
            break;
        }
    }
    if (i == ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount) {
        return FALSE;
    }
    for (; i < ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount - 1; i++) {
        ((W33Ent *)&((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes)[i] = ((W33Ent *)&((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes)[(u32)(i + 1)];
    }
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount--;
    return TRUE;
}

void DWCi_NodeInfoList_GetSelf(void) {
    s32 t0 = DWCi_GetMatchCnt();
    ((s32 (*)())DWCi_NodeInfoList_GetByProfileId)(*(u32 *)((u8 *)t0 + 0x678), 0x678);
}

s32 DWCi_NodeInfoList_GetHost(void) {
    s32 t0 = ((s32 (*)())DWCi_GetMatchCnt)();
    s32 t1 = *(u32 *)((u8 *)t0 + 0x50);
    if (t1 >= 1) {
        s32 t2 = ((s32 (*)())DWCi_GetMatchCnt)(t1);
        return (t2 + 0x54);
    }
    return 0;
}

s32 DWCi_NodeInfoList_GetByIndex(s32 p0) {
    s32 t0 = ((s32 (*)())DWCi_GetMatchCnt)();
    s32 t1 = *(u32 *)((u8 *)t0 + 0x50);
    if ((s32)p0 < t1) {
        s32 t2 = ((s32 (*)())DWCi_GetMatchCnt)(t1);
        return ((t2 + 0x54) + ((s32)p0 * 0x28));
    }
    return 0;
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

W33Ent *DWCi_NodeInfoList_GetByProfileId(u32 key) {
    s32 i;
    for (i = 0; i < ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount; i++) {
        if (key == ((W33Ent *)&((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes)[i].unk0) {
            return &((W33Ent *)&((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes)[i];
        }
    }
    return NULL;
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

DWCNode *DWCi_NodeInfoList_GetByAid(u8 aid) {
    s32 i;
    for (i = 0; i < ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount; i++) {
        if (aid == ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes[i].aid) {
            return &((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes[i];
        }
    }
    return NULL;
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

u8 DWCi_NodeInfoList_GetFreeAid(void) {
    u8 aid;
    s32 i;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount == 32) {
        return 0xff;
    }
    for (aid = 0; aid < 32; aid++) {
        for (i = 0; i < ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount; i++) {
            if (aid == ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodes[i].aid) {
                break;
            }
        }
        if (i == ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nodeCount) {
            return aid;
        }
    }
    return 0xff;
}

s32 DWCi_NodeInfoList_IsUnconnected(void) {
    s32 t0 = ((s32 (*)())DWCi_NodeInfoList_GetByProfileId)();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)())DWCi_NodeInfoList_GetSelf)(t0);
    if (t0 == t1) {
        return 0;
    }
    s32 t2 = (s32)DWCi_GetGT2ConnectionByAid(*(u8 *)((u8 *)t0 + 0x16));
    if (t2 == 0) {
        return 1;
    }
    return 0;
}

void DWCi_ClearNewNodeInfo(void) {
    s32 t0 = DWCi_GetMatchCnt();
    ((s32 (*)())DWCi_ClearNodeInfo)((t0 + 0x554), 0x554);
}

void DWCi_IsNewNodeInfoValid(void) {
    s32 t0 = DWCi_GetMatchCnt();
    ((s32 (*)())DWCi_IsNodeInfoValid)((t0 + 0x554), 0x554);
}

void DWCi_ClearNodeInfo(s32 p0) {
    MI_CpuFill8((void *)p0, 0, 0x28);
}

s32 DWCi_IsNodeInfoValid(u8 *p0) {
    if (*(u32 *)p0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

u64 DWCi_GetNextMeshMakingTick(void) {
    DWCNodeInfo *self;
    s32 n;
    s32 pos;
    u64 t;
    s32 i;
    DWCNodeInfo *e;

    self = ((DWCNodeInfo * (*)(void))DWCi_NodeInfoList_GetSelf)();
    t = OS_GetTick();
    t += 0x17f898;
    n = 0;
    pos = 0;
    if (DWCi_NodeInfoList_GetCount() > 2) {
        for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
            e = (DWCNodeInfo *)DWCi_NodeInfoList_GetByIndex(i);
            if (self == e) {
                pos = i;
            } else {
                DWCi_GetGT2ConnectionByAid(e->aid);
                if (DWCi_GetGT2ConnectionByAid(e->aid)) {
                    n++;
                }
            }
        }
    }
    t += (s64)n * 0x17f898ULL;
    t += ((s64)((DWCi_NodeInfoList_GetCount() - 1 - pos) * 6000) * 0x82eaULL) >> 6;
    return t;
}

BOOL DWCi_StopMeshMaking(void) {
    if (F32(0x5a4) == 0) {
        return FALSE;
    }
    F32(0x5a4) = 0;
    F32(0x5a8) = F32(0x61c);
    if (((BOOL (*)(void))DWCi_IsNewNodeInfoValid)()) {
        *(UnkEnt_02099bbc *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x5ac) = *(UnkEnt_02099bbc *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x554);
    } else {
        MI_CpuFill8(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x5ac, 0, 0x28);
    }
    if (F32(0x618) != 0) {
        u8 *p;
        ((void (*)(u32))NNCancel)(F32(0x618));
        F32(0x618) = 0;
        F8(0x5f8) = 0;
        F32(0x5fc) = 0;
        p = ((u8 * (*)(void))DWCi_GetMatchCnt)();
        *(u64 *)(p + 0x600) = 0;
    }
    if (F32(0x61c) == 3 || F32(0x61c) == 5 || F32(0x61c) == 6 || F32(0x61c) == 0xe || F32(0x61c) == 0xf) {
        if (F32(0x67c) != 0) {
            ((void (*)(u32))DWCi_CancelReservation)(0);
            if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                DWCi_ClearNewNodeInfo();
                return TRUE;
            }
        }
        F8(0x18) = 0;
        F32(0x5dc) = 0;
    }
    DWCi_ClearNewNodeInfo();
    return TRUE;
}

s32 DWCi_IsMatchUnlocked(void) {
    s32 t0 = DWCi_GetMatchCnt();
    return *(u32 *)((u8 *)t0 + 0x7c4);
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

BOOL DWCi_IsMatchLocked(void) {
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isLockEnabled == 0) {
        return FALSE;
    }
    if (DWC_IsServerMyself() &&
        (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType == 1 || ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType == 3 || ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType == 2) &&
        !DWCi_IsMatchUnlocked()) {
        return TRUE;
    }
    return FALSE;
}

s32 DWCi_GetTopologyType(void) {
    s32 t0 = DWCi_GetMatchCnt();
    return *(u32 *)((u8 *)t0 + 0x7b0);
}

void DWCi_ClearStoppedMeshInfo(void) {
    s32 t0 = ((s32 (*)())DWCi_GetMatchCnt)();
    *(u32 *)((u8 *)t0 + 0x5a8) = 0;
    s32 t1 = ((s32 (*)())DWCi_GetMatchCnt)(t0);
    MI_CpuFill8((void *)(t1 + 0x5ac), 0, 0x28);
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

void DWCi_FinishSuspendOnNewHost(void) {
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->suspendRequest != 0xff) {
        if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->suspendRequest == 1) {
            ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->suspendBitmap = DWC_GetAIDBitmap();
        } else {
            ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->suspendBitmap = 0;
        }
        DWCi_CallSuspendCallback(0);
    }
}

#pragma thumb reset

/* 40-byte entry in the table at 0x54 of the DWCi_GetMatchCnt object */

#pragma thumb on

void DWCi_CallSuspendCallback(s32 x) {
    if (((W33Obj * (*)(void))DWCi_GetMatchCnt)()->unk34) {
        ((W33Obj * (*)(void))DWCi_GetMatchCnt)()->unk34(x, ((W33Obj * (*)(void))DWCi_GetMatchCnt)()->unk2C, ((W33Obj * (*)(void))DWCi_GetMatchCnt)()->unk38);
    }
    if (x == 0) {
        qr2_send_statechanged((UnkStruct_020b0b84 *)((W33Obj * (*)(void))DWCi_GetMatchCnt)()->unk10);
    }
    ((W33Obj * (*)(void))DWCi_GetMatchCnt)()->unk2C = 0xff;
    ((W33Obj * (*)(void))DWCi_GetMatchCnt)()->unk48 = 0;
}

s32 DWCi_IsFullmeshTopology(void) {
    s32 t0 = DWCi_GetMatchCnt();
    if (*(u32 *)((u8 *)t0 + 0x7b0) == 2) {
        return 1;
    }
    return 0;
}

void DWCi_GetNodeCount(void) {
    DWCi_NodeInfoList_GetCount();
}

u8 DWCi_IsBuddyStatusLocked(u8 *p) {
    char buf[4] = {0, 0, 0, 0};
    u8 r = 0;
    if (DWC_GetCommonValueString(data_0210ec2c, buf, p + 8, 0x2f) > 0) {
        r = (u8)strtoul(buf, NULL, 10);
    }
    return r;
}

const char *DWCi_GetResvDenyMessage(s32 code) {
    switch (code) {
    case 0x10:
        return data_0210ed68;
    case 0x11:
        return data_0210ed88;
    case 0x12:
        return data_0210eda8;
    case 0x13:
        return data_0210edcc;
    case 0x14:
        return data_0210edec;
    case 0x15:
        return data_0210ee20;
    case 0x16:
        return data_0210ee64;
    case 0x17:
        return data_0210ee90;
    case 0x18:
        return data_0210eec4;
    default:
        return data_0210eee0;
    }
}

void DWCi_OnMatchStatusChange(void) {
    (*(DWCMatchWork *)&sMatchState_dwc_match).statusChangeTick = OS_GetTick();
}

void DWCi_SetMatchProfileId(s32 p0) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u32 *)((u8 *)t0 + 0x678) = p0;
}

void DWCi_RegisterReservedMatchKeys(void) {
    qr2_register_keyA(0x32, data_0210ec44);
    qr2_register_keyA(0x33, data_0210ed10);
    qr2_register_keyA(0x34, data_0210ed04);
    qr2_register_keyA(0x35, data_0210ed5c);
    qr2_register_keyA(0x36, data_0210ec74);
    qr2_register_keyA(0x37, data_0210ec80);
    qr2_register_keyA(0x38, data_0210ed1c);
}

#pragma thumb reset

