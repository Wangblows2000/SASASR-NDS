#include <nitro/types.h>
#include "libs/DWC/match/dwc_match.h"
#include "game/Save/GameData.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/base/dwc_account.h"
#include "libs/DWC/base/dwc_base64.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/DWC/common/dwc_common.h"
#include "libs/DWC/friend/dwc_friend.h"
#include "libs/DWC/login/dwc_login.h"
#include "libs/DWC/main/dwc_main.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/DWC/transport/dwc_transport.h"
#include "libs/GameSpy/gp/gp.h"
#include "libs/GameSpy/gt2/gt2Main.h"
#include "libs/GameSpy/gt2/gt2Utility.h"
#include "libs/GameSpy/natneg/natneg.h"
#include "libs/GameSpy/qr2/qr2.h"
#include "libs/GameSpy/serverbrowsing/sb_server.h"
#include "libs/GameSpy/serverbrowsing/sb_serverbrowsing.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct UnkAddr_02095110 UnkAddr_02095110;
typedef struct UnkDesc_02096960 UnkDesc_02096960;
typedef struct UnkMagic_0210ed28 UnkMagic_0210ed28;
typedef struct UnkRec93_02093b40 UnkRec93_02093b40;
typedef struct UnkStruct_02091ad0 UnkStruct_02091ad0;
typedef struct UnkStruct_021205fc_DWCi_CloseMatching UnkStruct_021205fc_DWCi_CloseMatching;
typedef struct UnkStruct_021205fc_DWCi_UpdateServerBrowserAsync UnkStruct_021205fc_DWCi_UpdateServerBrowserAsync;

typedef BOOL (*UnkFn_02095f2c)(u32, u32);

struct UnkStruct_021205fc_DWCi_CloseMatching {
    u8 pad0[0xc];
    u32 unkC;
    u32 unk10;
    u32 unk14;
};

struct UnkRec93_02093b40 {
    u8 idx;
    u8 b1;
    u8 pad2[2];
    u32 unk4;
};

struct UnkStruct_02091ad0 {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    u32 unk4;
};

struct UnkMagic_0210ed28 {
    u8 b[5];
};

struct UnkDesc_02096960 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u8 pad10[0x18];
};

typedef void (*UnkFn_02096960)(s32, s32, s32, s32, s32, u32);

struct UnkAddr_02095110 {
    u8 unk0;
    u8 unk1;
    u16 port;
    u32 addr;
};

typedef void (*UnkCb_02095110)(s32, u32);

typedef void (*UnkFn_02097090)(s32, s32, s32, s32, s32, u32);

struct UnkStruct_021205fc_DWCi_UpdateServerBrowserAsync {
    u32 unk0;
    u8 *unk4;
    u32 unk8;
    u32 unkC;
};

#pragma thumb on

BOOL DWCi_GT2UnrecognizedMessageCallback(s32 unused, u32 ip, s32 port, u8 *name, s32 e) {
    BOOL ret = FALSE;
    SOCSockAddrIn addr;
    u8 c;
    if (e == 0 || name == NULL) {
        return FALSE;
    }
    MIi_CpuClear32(0, &addr, 8);
    addr.family = 2;
    addr.addr = ip;
    addr.port = (u8)(port >> 8) | ((port << 8) & 0xff00);
    c = name[0];
    if ((c == 0xfe && name[1] == 0xfd) || c == 0x5c) {
        if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->qr2 != NULL) {
            qr2_parse_queryA(((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->qr2, name, e, &addr);
        }
    } else if (memcmp(name, ((u8 *)&NNMagicData), 6) == 0) {
        NNProcessData(name, e, &addr);
    } else {
        switch (c) {
        case 0xfe:
            return FALSE;
        }
        return ret;
    }
    return TRUE;
}

#pragma thumb reset

#define F32(o) (*(u32 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))
#define U16(o) (*(u16 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))
#define U8(o) (*(u8 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))
#define SWAP16(s) (u16)((((s) >> 8) & 0xff) | (((s) << 8) & 0xff00))

#pragma thumb on
void DWCi_GT2ConnectAttemptCallback(u32 a0, u32 sock, u32 ip, u16 port, s32 a4, const char *s5, u32 a6)
{
    s32 idx;
    s32 n = 0;
    s32 m;
    u32 *pp;
    UnkRec93_02093b40 *rec;

    if (((u8 * (*)(void))DWCi_GetMatchCnt)() != 0 && F32(0x61c) == 5) {
        return;
    }
    if (((u8 * (*)(void))DWCi_GetMatchCnt)() == 0 || F32(0x61c) != 6 || U8(0x62a) != 0) {
        ((void (*)(u32, const char *, s32))gt2Reject)(sock, data_0210ebec, -1);
        return;
    }
    if (s5 != 0 && a6 != 0) {
        n = strtoul(s5, 0, 10);
    }
    idx = DWCi_GetFreeConnectionIndex();
    if (idx == -1) {
        ((void (*)(u32, const char *, s32))gt2Reject)(sock, data_0210ebf8, -1);
        if (DWCi_StopMeshMaking() == 1) {
            DWCi_ClearSentCommand();
            DWCi_SetMatchStatus(1);
            return;
        }
        DWCi_StopMatchingWithError(6, -0x1543c);
        return;
    }
    if (ip != F32(0x564) || SWAP16(port) != U16(0x568)) {
        if (n == F32(0x554)) {
            F32(0x564) = ip;
            U16(0x568) = SWAP16(port);
        } else {
            ((void (*)(u32, const char *, s32))gt2Reject)(sock, data_0210ec04, -1);
            return;
        }
    }
    *(u64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x608) = 0;
    if (((BOOL (*)(u32, u32))gt2Accept)(sock, F32(0x8)) == 0) {
        DWCi_StopMatchingWithError(6, -0x13a1a);
        return;
    }
    DWCi_ClearSentCommand();
    if (F32(0x5a4) == 0 && DWCi_NodeInfoList_GetCount() == 1) {
        m = a4 >> 1;
        if (m >= 0xffff) {
            m = 0xffff;
        }
        U16(0x630) = m;
    }
    pp = (u32 *)DWCi_GetConnectionEntry(idx);
    rec = (UnkRec93_02093b40 *)DWCi_GetConnectionRecord(idx);
    *pp = sock;
    rec->idx = idx;
    rec->b1 = U8(0x56a);
    rec->unk4 = F32(0x554);
    DWCi_ResetLastRecvTick(rec->b1);
    gt2SetConnectionData((u8 *)sock, (s32)rec);
    DWCi_PostProcessConnection(2);
}

void DWCi_GetGT2ConnectMessage(s32 p0, s32 p1) {
    s32 t0 = DWCi_GetMatchCnt();
    OS_SNPrintf((void *)p0, p1, data_0210ec1c, *(u32 *)((u8 *)t0 + 0x678));
}

#define F16(o) (*(u16 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))
#define F8(o) (*(u8 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))

void DWCi_GT2ConnectedCallback(u32 a0, s32 a1) {
    char buf[0x18];
    if ((((u8 * (*)(void))DWCi_GetMatchCnt)() == NULL || (F32(0x61c) != 6 && F32(0x61c) != 0xf)) && F32(0x5a8) != 0xf) {
        return;
    }
    {
        if (a1 != 0) {
            s32 ret;
            u8 *w;
            char *url;
            if (DWCi_StopMeshMaking() == 1) {
                DWCi_SetMatchStatus(1);
                return;
            }
            if (F32(0x5a8) == 0xf) {
                DWCi_ClearStoppedMeshInfo();
                return;
            }
            if (a1 == 5) {
                return;
            }
            if (a1 == 6) {
                F8(0xc)++;
                if (F8(0xc) > 5) {
                    F8(0xc) = 0;
                    ((BOOL (*)(u32))DWCi_CancelPreConnectedServerProcess)(F32(0x554));
                    return;
                }
                DWCi_GetGT2ConnectMessage((s32)buf, 0x18);
                w = ((u8 * (*)(void))DWCi_GetMatchCnt)();
                url = gt2AddressToString(F32(0x564), F16(0x568), NULL);
                ret = gt2Connect((void *)**(u32 **)(w + 4), NULL, url, (s32)buf, -1, 0x1388, F32(8), 0);
                if (ret == 1) {
                    DWCi_HandleGT2Error_dwc_match(ret);
                    return;
                }
                if (ret != 0) {
                    if (((BOOL (*)(u32))DWCi_CancelPreConnectedServerProcess)(F32(0x554))) {
                        return;
                    }
                }
            } else {
                if (((BOOL (*)(u32))DWCi_CancelPreConnectedServerProcess)(F32(0x554))) {
                    return;
                }
            }
        } else {
            UnkStruct_02091ad0 *e;
            u32 *p;
            s32 id = DWCi_GetFreeConnectionIndex();
            if (id == -1) {
                DWCi_StopMatchingWithError(6, 0xfffeabc4);
                return;
            }
            p = (u32 *)DWCi_GetConnectionEntry(id);
            e = (UnkStruct_02091ad0 *)DWCi_GetConnectionRecord(id);
            *p = a0;
            e->unk0 = id;
            if (F32(0x5a8) != 0xf) {
                e->unk1 = F8(0x56a);
                e->unk4 = F32(0x554);
            } else {
                e->unk1 = F8(0x5c2);
                e->unk4 = F32(0x5ac);
            }
            DWCi_ResetLastRecvTick(e->unk1);
            gt2SetConnectionData((u8 *)a0, (s32)e);
            if (F32(0x61c) == 0xf || F32(0x5a8) == 0xf) {
                DWCi_PostProcessConnection(0);
            } else {
                DWCi_PostProcessConnection(1);
            }
        }
    }
}

void DWCi_ProcessGPMatchCommand(s32 unused, s32 b, u8 *str) {
    u32 buf[0x80];
    s32 n;
    s32 len = strlen(str) - 1;
    if (len == 0) {
        len = 0;
    } else {
        n = DWC_Base64Decode(str + 1, len, (u8 *)buf, 0x200);
        if (n == -1) {
            return;
        }
        if (n % 4 != 0 || n > 0x200) {
            return;
        }
        len = n / 4;
    }
    DWCi_ProcessRecvMatchCommand(str[0], b, 0, 0, buf, len);
}

void DWCi_ClearSentCommand(void) {
    s32 t0 = ((s32 (*)())DWCi_GetMatchCnt)();
    *(u8 *)((u8 *)t0 + 0x6d8) = 0xff;
    s32 t1 = ((s32 (*)())DWCi_GetMatchCnt)(t0, 0xff);
    *(u8 *)((u8 *)t1 + 0x6d9) = 0;
}

void DWCi_StopMatchingWithError(s32 a, s32 b) {
    s32 flag;
    DWCMatchControl *ctx;
    BOOL two;
    s32 r;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)() == NULL || a == 0) {
        return;
    }
    DWCi_CloseAllConnections();
    DWCi_SetError(a, b);
    flag = 1;
    DWCi_SetMatchGPStatus(1);
    if ((void *)((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->newClientProfileId != NULL) {
        flag = 0;
    }
    ctx = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
    two = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->role == 2;
    r = DWCi_GetFriendListIndex((s32)((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->newClientProfileId);
    ctx->matchedCallback(a, 0, flag, two, r, (void *)(u32)((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchedParam);
    DWCi_CloseMatching();
}

void DWCi_ClearHostedGroup(void) {
    s32 t0 = DWC_GetState();
    if (t0 == 3) {
        s32 t1 = ((s32 (*)())DWCi_GetMatchCnt)();
        *(u8 *)((u8 *)t1 + 0x17) = 0;
        s32 t2 = ((s32 (*)())DWCi_GetMatchCnt)();
        *(u32 *)((u8 *)t2 + 0x790) = 0;
        s32 t3 = ((s32 (*)())DWCi_GetMatchCnt)(t2, 0x790);
        qr2_send_statechanged((UnkStruct_020b0b84 *)*(u32 *)((u8 *)t3 + 0x10));
    }
}

void DWCi_ProcessMatchSyncPacket(s32 p0, s32 p1, s32 p2) {
    s32 t0 = DWCi_IsFullmeshTopology();
    if (t0 != 0) {
        ((s32 (*)())DWCi_ProcessMatchSyncPacketHybrid)(p0, p1, p2);
        return;
    }
    DWCi_ProcessMatchSyncPacketMesh(p0, p1, (UnkArg_02094058 *)p2);
}

#define F64(o) (*(u64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))

static inline void func_02094058_fill(DWCNode *d, u32 *e) {
    u8 *src;
    u8 *dst;
    MI_CpuFill8(d, 0, sizeof(*d));
    d->aid = e[0];
    d->hasPrivateAddr = e[0] >> 16;
    d->profileId = e[1];
    d->publicIp = e[2];
    d->localIp = e[3];
    d->publicPort = e[4] >> 16;
    d->localPort = e[4];
    dst = d->userData;
    src = (u8 *)&e[5];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void DWCi_ProcessMatchSyncPacketMesh(u32 a0, s32 a1, UnkArg_02094058 *a2) {
    switch (a1) {
    case 2:
        if (F32(0x61c) == 1) {
            s32 t;
            u32 v;
            if (a2->n == 1) {
                F32(0x680) = 0;
                F32(0x57c) = 0;
                v = a2->e[0][0];
                F32(0x7c8) = v;
                if (DWCi_IsFullmeshTopology()) {
                    DWCi_NodeInfoList_AddFront((DWCNode *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x554));
                }
            } else {
                DWCNode d;
                func_02094058_fill(&d, a2->e[0]);
                *(DWCNode *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x57c) = d;
                v = *(u32 *)((u8 *)a2 + 0x1c);
                F32(0x7c8) = v;
                F32(0x680) = d.profileId;
            }
            if (DWCi_NodeInfoList_GetCount() == 1) {
                t = 90000;
            } else {
                t = DWCi_NodeInfoList_GetCount() * 12000;
            }
            *(s64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x670) = t;
            F8(0x62e) = 0;
            DWCi_SetMatchStatus(8);
            DWCi_SendMatchSynPacket(a0, 3);
        }
        break;
    case 3:
        if (F32(0x61c) == 0x13) {
            u64 t;
            u8 *b = (u8 *)a2;
            u16 v = b[0] | (b[1] << 8);
            F32(0x650) |= 1 << a0;
            if (v > F16(0x630)) {
                F16(0x630) = v;
            }
            if (DWCi_GetClientAidBitmap(0) == F32(0x650)) {
                F32(0x7c8) = DWCi_GetMathRand32(-2) + 1;
                DWCi_SendMatchSynAckToAll();
                F8(0x62c) = 0;
                t = OS_GetTick();
                F64(0x658) = t;
            }
        } else {
            DWCi_SendMatchSynPacket(a0, 4);
        }
        break;
    case 4:
        if (F32(0x61c) == 8) {
            u32 v;
            s32 n = a2->n;
            if (n != 0) {
                s32 i = 0;
                if (n > 0) do {
                    DWCNode d;
                    s32 last = n - 1;
                    u32 *e = &((u32 *)a2 + 1)[(u32)((last - i) * 6)];
                    func_02094058_fill(&d, e);
                    DWCi_NodeInfoList_AddFront(&d);
                } while (++i < n);
                v = ((u32 *)a2 + 1)[(u32)(n * 6)];
                F32(0x7c8) = v;
                DWCi_NodeInfoList_AddFront((DWCNode *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x554));
                DWCi_ClearNewNodeInfo();
            } else {
                v = a2->e[0][0];
                F32(0x7c8) = v;
            }
            DWCi_PostProcessConnection(3);
        }
        break;
    }
}

void DWCi_ProcessMatchSyncPacketHybrid(void) {
    ((s32 (*)())DWCi_ProcessMatchSyncPacketMesh)();
}

void DWCi_CloseConnectionsNotInBitmap(u32 mask) {
    u32 cur = DWC_GetAIDBitmap();
    u32 diff = cur & (cur ^ mask);
    u8 i;
    if (diff != 0) {
        for (i = 0; i < 0x20; i++) {
            if ((1 << i) & diff) {
                DWCi_CloseConnectionHardByAid(i);
            }
        }
    }
}

void DWCi_ProcessAidBitmapCommand(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = *(u32 *)((u8 *)p0 + 0x4);
    s32 t2 = *(u32 *)((u8 *)p0 + 0x8);
    s32 t3 = DWC_IsServerMyself();
    if (t3 == 0) {
        s32 t4 = DWCi_GetMatchCnt();
        s32 t5 = *(u32 *)((u8 *)t4 + 0x7c8);
        if (t2 == t5) {
            s32 t6 = ((s32 (*)())DWCi_NodeInfoList_GetHost)(t5, 0x7c8);
            if (t6 != 0) {
                if (*(u32 *)t6 == t0) {
                    DWCi_CloseConnectionsNotInBitmap(t1);
                }
            }
        }
    }
}

#define F32_DWCi_ProcessClosedInMatching(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_ProcessClosedInMatching(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_ProcessClosedInMatching(s32 a0, s32 a1) {
    if (DWC_GetState() != 4) {
        return FALSE;
    }
    if (F8_DWCi_ProcessClosedInMatching(0x14) == 2) {
        return TRUE;
    }
    if (a0 != 0) {
        DWCi_StopMatchingWithError(a0, a1 - 80000);
        return TRUE;
    }
    if (F8_DWCi_ProcessClosedInMatching(0x62a) == 1 || F8_DWCi_ProcessClosedInMatching(0x629) == 1) {
        return TRUE;
    }
    if (F32_DWCi_ProcessClosedInMatching(0x618) != 0) {
        ((void (*)(u32))NNCancel)(F32_DWCi_ProcessClosedInMatching(0x618));
        F32_DWCi_ProcessClosedInMatching(0x618) = 0;
    }
    if (DWCi_NodeInfoList_GetCount() > 1) {
        if (F8_DWCi_ProcessClosedInMatching(0x629) == 0) {
            F8_DWCi_ProcessClosedInMatching(0x629) = 2;
            gt2CloseAllConnectionsHard((u8 *)**(u32 **)(DWCi_GetMatchCnt() + 4));
        }
    } else if (F8_DWCi_ProcessClosedInMatching(0x15) == 3) {
        DWCi_StopMatchingWithError(0x15, -80430);
    } else if (F32_DWCi_ProcessClosedInMatching(0x61c) == 1) {
        DWCi_SetMatchStatus(0x15);
        u64 v = OS_GetTick();
        u8 *p = (u8 *)DWCi_GetMatchCnt();
        *(u32 *)(p + 0x668) = (u32)v;
        *(u32 *)(p + 0x66c) = (u32)(v >> 32);
    } else {
        DWCi_RestartFromCancel(1);
    }
    return TRUE;
}

void DWCi_RestartAfterClientClosed(s32 p0) {
    s32 t0 = DWCi_GetMatchCnt();
    if (*(u8 *)((u8 *)t0 + 0x629) != 1) {
        ((s32 (*)())DWCi_CancelPreConnectedServerProcess)(p0, 0x629);
    }
}

void DWCi_SetMatchGPStatus(u32 a0) {
    char tmp[16];
    char out[0x24];
    s32 n;
    OS_SNPrintf(tmp + 3, 0xc, data_0210ec1c, ((u8 * (*)(void))DWCi_GetMatchCnt)()[0x17] + 1);
    DWC_SetCommonKeyValueString((s32)data_0210ec20, (s32)(tmp + 3), (s32)out, 0x2f);
    n = DWCi_NodeInfoList_GetCount();
    if (((u8 * (*)(void))DWCi_GetMatchCnt)()[0x15] == 2 && n == 0) {
        n = 1;
    }
    OS_SNPrintf(tmp + 3, 0xc, data_0210ec1c, n);
    ((void (*)(const char *, const char *, char *, s32))DWC_AddCommonKeyValueString)(data_0210ec24, tmp + 3, out, 0x2f);
    OS_SNPrintf(tmp + 3, 0xc, data_0210ec1c, 0x5a);
    ((void (*)(const char *, const char *, char *, s32))DWC_AddCommonKeyValueString)(data_0210ec28, tmp + 3, out, 0x2f);
    OS_SNPrintf(tmp + 3, 0xc, data_0210ec1c, DWCi_IsMatchLocked() ? 1 : 0);
    ((void (*)(const char *, const char *, char *, s32))DWC_AddCommonKeyValueString)(data_0210ec2c, tmp + 3, out, 0x2f);
    DWCi_SetGPStatus(a0, out, 0);
}

void DWCi_MatchShutdown(void) {
    DWCi_SetMatchCnt(0);
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sMatchState_dwc_match) + 0xc);
    if (t0 != 0) {
        ((s32 (*)())DWC_Free)(4, t0, 0);
        *(u32 *)((u8 *)((u8 *)&sMatchState_dwc_match) + 0xc) = 0;
    }
    DWCi_ClearGameMatchKeys();
}

s32 DWCi_IsMatchShutdown(void) {
    s32 t0 = DWCi_GetMatchCnt();
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

void DWCi_InitMatchParam(s32 a0) {
    F8(0xc) = 0;
    F8(0x5f8) = 0;
    F16(0x5fa) = DWCi_GetMathRand32(0x10000);
    F32(0x5fc) = 0;
    F64(0x600) = 0;
    F64(0x608) = 0;
    F8(0x620) = 0;
    F8(0x62a) = 0;
    F8(0x62b) = 0;
    F8(0x62c) = 0;
    F8(0x62d) = 0;
    F8(0x628) = 0;
    F8(0x629) = 0;
    F16(0x632) = 0;
    F64(0x658) = 0;
    F64(0x668) = 0;
    MIi_CpuClear32(0, ((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x6d8, 0x98);
    F32(0x5a4) = 0;
    DWCi_ClearStoppedMeshInfo();
    if (a0 == 2) {
        if (DWCi_GetHostState() == 2) {
            DWCi_SetMatchStatus(0xd);
            return;
        }
        if (DWCi_GetHostState() == 1) {
            DWCi_SetMatchStatus(1);
            return;
        }
        return;
    }
    F8(0x18) = 0;
    F32(0x5dc) = 0;
    F32(0x5e4) = 0;
    F16(0x630) = 0;
    F8(0x621) = 0;
    F32(0x638) = 0;
    F64(0x63c) = 0;
    F32(0x644) = 0;
    F64(0x648) = 0;
    F32(0x650) = 0;
    F32(0x67c) = 0;
    MIi_CpuClear32(0, ((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x610, 0xc);
    F32(0x788) = 0;
    F32(0x78c) = 0;
    F8(0x794) = 0;
    F8(0x7a8) = 1;
    F32(0x7ac) = 0;
    F8(0x16) = 0;
    F8(0xd) = 0;
    F32(0x7b8) = 0;
    F32(0x7c0) = 0;
    DWCi_NodeInfoList_Clear();
    DWCi_ClearNewNodeInfo();
    F32(0x57c) = 0;
    if (a0 == 1) {
        if (F8(0x15) == 0 || F8(0x15) == 1) {
            DWCi_SetMatchStatus(0x16);
            return;
        }
        return;
    }
    F8(0x14) = 0;
    F8(0x17) = 0;
    *(char *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x4c) = 0;
    F32(0x680) = 0;
    F8(0x62e) = 0;
    F64(0x670) = 0;
    F32(0x778) = 0;
    F32(0x77c) = 0;
    MI_CpuFill8(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x7bc, 0, 4);
}

void DWCi_InitMatching(u8 a, u8 b, W32ConnCb cb, u32 arg) {
    DWCi_InitMatchParam(0);
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk14 = a;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk17 = b;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->cb = cb;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->cbArg = arg;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk5F9 = 0;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk2C = 0xff;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk30 = 0;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk16 = 0;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk7A8 = 1;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk7AC = 0;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk17 = b;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk1C = 0;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk28 = 0;
    {
        W32Obj *o = ((W32Obj * (*)(void))DWCi_GetMatchCnt)();
        o->unk20 = 0;
        o->unk24 = 0;
    }
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk48 = 0;
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk7C4 = 1;
    {
        W32Obj *o = ((W32Obj * (*)(void))DWCi_GetMatchCnt)();
        o->unk7CC = 0;
        o->unk7D0 = 0;
    }
    ((W32Obj * (*)(void))DWCi_GetMatchCnt)()->unk634 = 0;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_CloseMatching(void) {
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)() == NULL) {
        return;
    }
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->serverBrowser != NULL) {
        if ((*(UnkStruct_021205fc_DWCi_CloseMatching *)&sMatchState_dwc_match).unk14 == 0) {
            ServerBrowserFree((s32)((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->serverBrowser);
            ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->serverBrowser = NULL;
        } else {
            (*(UnkStruct_021205fc_DWCi_CloseMatching *)&sMatchState_dwc_match).unk10 = 1;
        }
    }
    DWCi_FreeNatNegotiation();
    DWCi_SetMatchStatus(0);
    if ((*(UnkStruct_021205fc_DWCi_CloseMatching *)&sMatchState_dwc_match).unkC != 0) {
        ((void (*)(s32, u32, s32))DWC_Free)(4, (*(UnkStruct_021205fc_DWCi_CloseMatching *)&sMatchState_dwc_match).unkC, 0);
        (*(UnkStruct_021205fc_DWCi_CloseMatching *)&sMatchState_dwc_match).unkC = 0;
    }
    DWCi_ClearGameMatchKeys();
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isQR2ShutdownRequested = 1;
    DWCi_NodeInfoList_Clear();
    DWCi_ClearNewNodeInfo();
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isUnlocked = 1;
    DWCi_SetMatchGPStatus(1);
}

/* volatile: keeps the stacked 5th argument of DWCi_GetDefaultMatchFilter between the loads */
#define F32_DWCi_UpdateServerBrowserAsync(o) (*(volatile u32 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))
#define F8_DWCi_UpdateServerBrowserAsync(o) (*(volatile u8 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))

s32 DWCi_UpdateServerBrowserAsync(u32 a0) {
    char str[0x100];
    u8 buf[0xcc];
    s32 n;
    s32 flag;
    s32 i;
    s32 ret;
    u8 mode;
    s32 len;

    n = 6;
    buf[0] = 8;
    buf[1] = 10;
    buf[2] = 0x32;
    buf[3] = 0x33;
    buf[4] = 0x34;
    buf[5] = 0x35;
    buf[6] = 0x36;
    buf[7] = 0x37;
    buf[8] = 0x38;
    flag = 1;
    n += 3;
    if (F8_DWCi_UpdateServerBrowserAsync(0x15) == 0 || F8_DWCi_UpdateServerBrowserAsync(0x15) == 1) {
        for (i = 0; i < 0x9a; i++) {
            u8 c = sGameMatchKeys_dwc_match[i].unk0;
            if (c != 0) {
                buf[n] = c;
                n++;
            }
        }
    }
    switch ((s32)F32_DWCi_UpdateServerBrowserAsync(0x61c)) {
    case 2:
        if (sMatchTuning_dwc_match == -2) {
            mode = F8_DWCi_UpdateServerBrowserAsync(0x7a8) == 1 ? 2 : 3;
            F8_DWCi_UpdateServerBrowserAsync(0x7a8) = 0;
        } else if (sMatchTuning_dwc_match == -1) {
            mode = F8_DWCi_UpdateServerBrowserAsync(0x7a8) != 0 ? 2 : 0;
            F8_DWCi_UpdateServerBrowserAsync(0x7a8) ^= 1;
        } else {
            mode = ((s32 (*)(s32))DWCi_GetMathRand32)(100) < sMatchTuning_dwc_match ? 2 : 0;
        }
        len = DWCi_GetDefaultMatchFilter(str, (const char *)F32_DWCi_UpdateServerBrowserAsync(0x678), (const char *)F8_DWCi_UpdateServerBrowserAsync(0x17), (const char *)F8_DWCi_UpdateServerBrowserAsync(0x15), mode);
        if ((*(UnkStruct_021205fc_DWCi_UpdateServerBrowserAsync *)&sMatchState_dwc_match).unkC != 0) {
            OS_SNPrintf(str + len, 0x100 - len, data_0210ec30, (*(UnkStruct_021205fc_DWCi_UpdateServerBrowserAsync *)&sMatchState_dwc_match).unkC);
            str[0xff] = 0;
        }
        F32_DWCi_UpdateServerBrowserAsync(0x7ac)++;
        break;
    case 3:
    case 4:
    case 0x16:
        OS_SNPrintf(str, 0x100, data_0210ec3c, data_0210ec44, a0);
        F32_DWCi_UpdateServerBrowserAsync(0x67c) = a0;
        break;
    case 9:
    case 10:
    case 11:
        OS_SNPrintf(str, 0x100, data_0210ec3c, data_0210ec44, a0);
        flag = 0;
        break;
    case 12:
        OS_SNPrintf(str, 0x100, data_0210ec4c, data_0210ec74, F32_DWCi_UpdateServerBrowserAsync(0x790), data_0210ec80, 2,
                      data_0210ec44, F32_DWCi_UpdateServerBrowserAsync(0x678));
        break;
    }
    ServerBrowserClear(F32_DWCi_UpdateServerBrowserAsync(0x5e0));
    for (i = 0; i < 1; i++) {
        ret = ServerBrowserLimitUpdate((void *)F32_DWCi_UpdateServerBrowserAsync(0x5e0), flag, 0, buf, n, (u32)str, 6);
        if (ret == 0 || ret != 2) {
            break;
        }
    }
    if (ret == 0) {
        u64 t = OS_GetTick();
        F64(0x5f0) = t + 0xefb5f7;
    }
    return ret;
}

s32 DWCi_GetDefaultMatchFilter(char *buf, const char *a, const char *b, const char *c, u8 type) {
    char tmp[0x100];
    if (type == 3) {
        OS_SNPrintf(tmp, 0x100, data_0210ec90, data_0210ec80, 0, data_0210ec80, 2);
    } else {
        OS_SNPrintf(tmp, 0x100, data_0210ec3c, data_0210ec80, type);
    }
    OS_SNPrintf(buf, 0x100, data_0210eca8, data_0210ed04, 0x5a, data_0210ec44, a, b, b,
                  data_0210ed10, c, data_0210ed1c, 0, tmp);
    return strlen(buf);
}

BOOL DWCi_IsPrivateIp(u32 ip) {
    u32 h = ((ip >> 24) & 0xff) | ((ip >> 8) & 0xff00) | ((ip << 8) & 0xff0000) | ((ip << 24) & 0xff000000);
    u8 a = (u8)((h & 0xff000000) >> 24);
    u8 b = (u8)((h & 0xff0000) >> 16);
    if (a == 10) {
        return TRUE;
    }
    if (a == 0xac && b >= 0x10 && b <= 0x1f) {
        return TRUE;
    }
    if (a == 0xc0 && b == 0xa8) {
        return TRUE;
    }
    return FALSE;
}

s32 DWCi_StartNatNegotiation(s32 a0, u32 a1, DWCNode *a2) {
    s32 ret = 0;
    BOOL flag;
    if (a0 == 0) {
        a1 = (u16)F32(0x678) | (F16(0x5fa) << 16);
        if (a2->hasPrivateAddr != 0) {
            if (a2->publicIp == ServerBrowserGetMyPublicIPAddr(F32(0x5e0))) {
                a2->connectIp = a2->localIp;
                a2->connectPort = a2->localPort;
                flag = FALSE;
            } else {
                flag = TRUE;
            }
        } else if (DWCi_IsPrivateIp(SOC_GetHostID())) {
            flag = TRUE;
        } else {
            a2->connectIp = a2->publicIp;
            a2->connectPort = a2->publicPort;
            flag = FALSE;
        }
        if (flag) {
            F16(0x5fa) = DWCi_GetMathRand32(0x10000);
            F32(0x618) = a1;
        } else {
            u32 arr[2];
            s32 r;
            arr[0] = SOC_GetHostID();
            arr[1] = gt2GetLocalPort((u8 *)**(u32 **)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 4));
            r = DWCi_SendMatchCommand(6, a2->profileId, a2->publicIp, a2->publicPort, arr, 2);
            F8(0x6d9) = 0;
            if (r != 0) {
                return 2;
            }
            F32(0x618) = 0;
        }
        F8(0x610) = 0;
        F8(0x611) = 0;
        F16(0x612) = a2->publicPort;
        F32(0x614) = a2->publicIp;
    } else {
        F8(0x610) = 1;
        flag = TRUE;
        F8(0x611) = 0;
        F16(0x612) = 0;
        F32(0x614) = 0;
        F32(0x618) = a1;
    }
    if (flag) {
        ret = DWCi_DoNatNegotiationAsync((DWCNNInfo *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x610));
    } else {
        u32 h = gt2GetSocketSOCKET((u8 *)**(u32 **)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 4));
        DWCi_NNCompletedCallback(0, h, 0, (DWCNNInfo *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x610));
        F64(0x608) = 0;
    }
    return ret;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

s32 DWCi_DoNatNegotiationAsync(DWCNNInfo *p) {
    s32 i;
    s32 r;
    DWCMatchControl *o;
    if (p->isServer == 0) {
        o = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
        ServerBrowserSendNatNegotiateCookieToServer((s32)o->serverBrowser, (s32)gt2AddressToString(p->ip, 0, 0), p->port, p->cookie);
        if (((BOOL (*)(void))DWCi_HandleSBError)()) {
            return 2;
        }
    }
    for (i = 0; i < 1; i++) {
        r = NNBeginNegotiationWithSocket(gt2GetSocketSOCKET((u8 *)(u32)*((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->gt2Socket), p->cookie, p->isServer,
                          (s32)DWCi_NNProgressCallback, (s32)DWCi_NNCompletedCallback, (s32)p);
        if (r == 0 || r != 3) {
            break;
        }
    }
    return r;
}

s32 DWCi_IsGt2Reachable(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())DWCi_GetConnectionEntryByProfileId)(p1, 1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = (s32)DWCi_NodeInfoList_GetByProfileId(p1);
    s32 v2 = 1;
    if (t1 == 0) {
        v2 = 0;
    }
    return v2;
}

s32 DWCi_SendMatchCommand(s32 a0, u32 a1, u32 a2, u16 a3, void *s0, u32 s1) {
    DWCMatchCommandPacket st;
    char buf[0x200];
    s32 ret;
    if (((BOOL (*)(void))DWCi_IsGt2Reachable)()) {
        DWCMatchSynNode *e = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByProfileId(a1);
        ((void (*)(DWCMatchCommandPacket *, s32, void *, u32))DWCi_MakeMatchCommandPacket)(&st, a0, s0, s1);
        DWCi_SendUnreliable(DWC_GetMyAID(), e->attemptUserData[2], &st, st.size + 0x14, 0);
        ret = 0;
    } else if (gpIsBuddy((u8 **)F32(0), a1)) {
        s32 n = 0;
        if (s0 != NULL && s1 != 0) {
            n = DWC_Base64Encode(s0, s1 * 4, buf, 0x200);
        }
        buf[n] = 0;
        ret = ((s32 (*)(u32, s32, u32, char *))DWCi_SendGPBuddyMsgCommand)(F32(0), a0, a1, buf);
    } else {
        if (a2 == 0) {
            DWCMatchSynNode *e = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByProfileId(a1);
            a2 = e->profileId;
            a3 = (*(u16 *)&e->localIp);
        }
        ret = ((s32 (*)(s32, u32, u16, void *, u32))DWCi_SendSBMsgCommand)(a0, a2, a3, s0, s1);
    }
    if (a0 == 2 || a0 == 6 || (u8)(a0 + 0xf8) <= 1) {
        u64 v;
        *(u8 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x6d8) = a0;
        *(u16 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x6da) = a3;
        F32(0x6dc) = a2;
        F32(0x760) = a1;
        F32(0x764) = s1;
        v = OS_GetTick();
        *(u64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x768) = v;
        if (s0 != NULL && s1 != 0) {
            MIi_CpuCopy32(s0, ((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x6e0, s1 * 4);
        }
    }
    return ret;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_MakeMatchCommandPacket(DWCMatchCommandPacket *dst, u8 type, const void *src, s32 n) {
    if (src != NULL && n != 0) {
        MIi_CpuCopy32(src, ((u32 *)&dst->data), n * 4);
    } else {
        n = 0;
    }
    *(UnkMagic_0210ed28 *)dst->magic = (*(UnkMagic_0210ed28 *)data_0210ed28);
    dst->version = 0x5a;
    dst->command = type;
    dst->size = n * 4;
    dst->publicPort = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->publicPort;
    dst->publicIp = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->publicIp;
    dst->profileId = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->profileId;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_SendSBMsgCommand(u8 type, u32 a, u32 b, const void *src, s32 n) {
    DWCMatchCommandPacket buf;
    s32 i;
    s32 r;
    DWCMatchControl *o;
    DWCi_MakeMatchCommandPacket(&buf, type, src, n);
    for (i = 0; i < 1; i++) {
        o = (DWCMatchControl *)DWCi_GetMatchCnt();
        r = ((s32 (*)(void *, s32, u32, DWCMatchCommandPacket *, s32))ServerBrowserSendMessageToServer)(o->serverBrowser, (s32)gt2AddressToString(a, 0, 0), b, &buf, buf.size + 0x14);
        if (r == 0 || r != 2) {
            break;
        }
    }
}

void DWCi_SendGPBuddyMsgCommand(s32 a, u8 type, u32 c, const char *str) {
    char buf[0x200];
    char *p;
    s32 n = OS_SNPrintf(buf, 0x200, data_0210ed30, data_0210ed38, 0x5a, data_0210ed40);
    buf[n] = type;
    p = &(buf + 1)[n]; /* base first: buf[n + 1] adds n before the base */
    *p = 0;
    if (str != NULL) {
        s32 len = strlen(str);
        MI_CpuCopy8(str, p, len);
        p[len] = 0;
    }
    gpSendBuddyMessageA((u8 **)a, c, (int)buf);
}

#pragma thumb reset

#define CTX() ((u8 * (*)(void))DWCi_GetMatchCnt)()
#define F32_DWCi_ProcessRecvMatchCommand(o) (*(u32 *)(CTX() + (o)))
#define S32(o) (*(s32 *)(CTX() + (o)))
#define U8_DWCi_ProcessRecvMatchCommand(o) (*(u8 *)(CTX() + (o)))
#define F64_DWCi_ProcessRecvMatchCommand(o) (*(u64 *)(CTX() + (o)))
#define PEER(o) (*(DWCNodeInfo *)(CTX() + (o)))

#pragma thumb on

static inline u32 GetWord(const u32 *d, s32 i)
{
    return d[i];
}

BOOL DWCi_ProcessRecvMatchCommand(u8 cmd, u32 src, u32 a2, u16 a3, const u32 *data, s32 len)
{
    u32 msg[65];
    DWCNodeInfo peer;
    DWCNodeInfo peer2;
    UnkAddr_02095110 sa;
    u32 v48;
    u8 ret;
    u32 saved;
    u32 d0;
    u32 d9;
    u32 e0;
    u32 e9;
    u32 h0;
    u8 h2;
    BOOL flag;
    s32 n;
    u8 idx;
    s32 i;
    u64 now;
    DWCNodeInfo *e;
    s32 x;
    u32 y;
    u32 z;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 v;
    u16 w;

    n = 0;
    if (CTX() == NULL || F32_DWCi_ProcessRecvMatchCommand(0x61c) == 0) {
        return 1;
    }
    if (DWC_GetState() == 4 && F32_DWCi_ProcessRecvMatchCommand(0x61c) == 1 && DWCi_NodeInfoList_GetCount() > 0 && src == ((DWCNodeInfo * (*)(s32))DWCi_NodeInfoList_GetByIndex)(n)->profileId) {
        DWCi_ResetPolling();
    }
    switch (cmd) {
    case 1:
        d0 = data[0];
        ((void (*)(void *, u32, u32))MI_CpuFill8)(&peer, 0, sizeof(peer));
        peer.profileId = src;
        peer.aid = 0xff;
        peer.publicIp = data[1];
        peer.publicPort = data[2];
        peer.localIp = data[3];
        peer.localPort = data[4];
        peer.hasPrivateAddress = data[5];
        y = data[6];
        z = data[7];
        __memcpy(&peer.attemptUserData, &data[8], 4);
        d9 = data[9];
        flag = FALSE;
        if (len >= 11 && data[10] == 1) {
            flag = TRUE;
        }
        ret = ((u8 (*)(u32, u32, u16, u32, u32, u32, void *, u32))DWCi_CheckResvCommand)(peer.profileId, peer.publicIp, peer.publicPort, d0, y != 0 ? 1 : 0, z, &peer.attemptUserData, flag);
        if (ret == 2) {
            DWCi_ClearNewNodeInfo();
            PEER(0x554) = peer;
            ((void (*)(u32, u32, u16))DWCi_AcceptReservation)(src, a2, a3);
            if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                return 0;
            }
            if (F32_DWCi_ProcessRecvMatchCommand(0x5a4) != 0) {
                e = ((DWCNodeInfo * (*)(u32))DWCi_NodeInfoList_GetByProfileId)(F32_DWCi_ProcessRecvMatchCommand(0x554));
                U8_DWCi_ProcessRecvMatchCommand(0x56a) = e->aid;
            }
            if (F32_DWCi_ProcessRecvMatchCommand(0x5a4) == 0 && U8_DWCi_ProcessRecvMatchCommand(0x14) == 2 && F32_DWCi_ProcessRecvMatchCommand(0x61c) != 0xe &&
                ((U8_DWCi_ProcessRecvMatchCommand(0x15) != 0 && U8_DWCi_ProcessRecvMatchCommand(0x15) != 1) || U8_DWCi_ProcessRecvMatchCommand(0xd) != 0) && F32_DWCi_ProcessRecvMatchCommand(0x778) != 0) {
                ((UnkCb_02095110)F32_DWCi_ProcessRecvMatchCommand(0x778))(DWCi_GetFriendListIndex(src), F32_DWCi_ProcessRecvMatchCommand(0x77c));
            }
            e = ((DWCNodeInfo * (*)(void))DWCi_NodeInfoList_GetSelf)();
            n = 0;
            msg[n++] = U8_DWCi_ProcessRecvMatchCommand(0x17);
            msg[n++] = e->aid;
            msg[n++] = e->profileId;
            msg[n++] = e->publicIp;
            msg[n++] = e->publicPort;
            msg[n++] = e->localIp;
            msg[n++] = e->localPort;
            msg[n++] = e->hasPrivateAddress;
            msg[n++] = *(u32 *)&e->attemptUserData;
            msg[n++] = F32_DWCi_ProcessRecvMatchCommand(0x790);
            msg[n++] = U8_DWCi_ProcessRecvMatchCommand(0x56a);
            msg[n++] = d9;
            msg[n++] = DWCi_NodeInfoList_GetCount();
            msg[n++] = F32_DWCi_ProcessRecvMatchCommand(0x5a4) != 0 ? 1 : 0;
            CTX();
            ((void (*)(u32))DWCi_SetMatchStatus)(0xe);
        } else if (ret == 3) {
            ((void (*)(u32))DWCi_GetResvDenyMessage)(U8_DWCi_ProcessRecvMatchCommand(0x7b4));
            msg[0] = U8_DWCi_ProcessRecvMatchCommand(0x7b4);
            n = 1;
        }
        if (ret != 0xff) {
            ((s32 (*)(s32, u32, u32, u16, void *, s32))DWCi_SendMatchCommand)(ret, peer.profileId, peer.publicIp, peer.publicPort, msg, n);
            if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                return 0;
            }
        }
        break;
    case 2:
        e0 = data[0];
        if (F32_DWCi_ProcessRecvMatchCommand(0x61c) != 3 || src != F32_DWCi_ProcessRecvMatchCommand(0x67c) || src != data[2]) {
            break;
        }
        if (F32_DWCi_ProcessRecvMatchCommand(0x634) == GetWord(data, 11) && (len < 14 || (data[13] == 1 ? 1 : 0) == F32_DWCi_ProcessRecvMatchCommand(0x5a4))) {
            U8_DWCi_ProcessRecvMatchCommand(0x628) = 0;
            F32_DWCi_ProcessRecvMatchCommand(0x644) = 0;
            F32_DWCi_ProcessRecvMatchCommand(0x638) = 0;
            idx = 1;
            ((void (*)(void *, u32, u32))MI_CpuFill8)(&peer2, 0, sizeof(peer2));
            peer2.aid = data[idx++];
            peer2.profileId = data[idx++];
            peer2.publicIp = data[idx++];
            peer2.publicPort = data[idx++];
            peer2.localIp = data[idx++];
            peer2.localPort = data[idx++];
            peer2.hasPrivateAddress = data[idx++];
            __memcpy(&peer2.attemptUserData, &data[idx++], 4);
            e9 = data[idx++];
            if (F32_DWCi_ProcessRecvMatchCommand(0x5a4) == 0) {
                ((DWCNodeInfo * (*)(void))DWCi_NodeInfoList_GetSelf)()->aid = data[idx];
            }
            PEER(0x554) = peer2;
            if (U8_DWCi_ProcessRecvMatchCommand(0x14) == 3) {
                F32_DWCi_ProcessRecvMatchCommand(0x790) = e9;
                U8_DWCi_ProcessRecvMatchCommand(0x17) = e0;
            }
            if (U8_DWCi_ProcessRecvMatchCommand(0x15) == 1 && F32_DWCi_ProcessRecvMatchCommand(0x780) != 0 && F32_DWCi_ProcessRecvMatchCommand(0x5a4) == 0 && F32_DWCi_ProcessRecvMatchCommand(0x798) == 0) {
                ((void (*)(u32))DWCi_SetMatchStatus)(4);
                if (((BOOL (*)(s32))DWCi_HandleSBError)(DWCi_UpdateServerBrowserAsync(src))) {
                    return 0;
                }
                break;
            }
            ((void (*)(u32))DWCi_SetMatchStatus)(5);
            if (((BOOL (*)(s32))DWCi_HandleNNError)(((s32 (*)(u32, u32, void *))DWCi_StartNatNegotiation)(0, 0, CTX() + 0x554))) {
                return 0;
            }
        }
        break;
    case 3:
        if (F32_DWCi_ProcessRecvMatchCommand(0x61c) == 3 && src == F32_DWCi_ProcessRecvMatchCommand(0x67c)) {
            x = data[0];
            if (((s32 (*)(void))DWCi_StopMeshMaking)() == 1) {
                ((void (*)(u32))DWCi_SetMatchStatus)(1);
                break;
            }
            if (F32_DWCi_ProcessRecvMatchCommand(0x798) != 0 || U8_DWCi_ProcessRecvMatchCommand(0x15) == 3) {
                DWCi_StopMatchingWithError(x != 0x10 ? 0x14 : 0xc, 0);
                return 0;
            }
            return ((s32 (*)(u32))DWCi_RetryReserving)(F32_DWCi_ProcessRecvMatchCommand(0x67c));
        }
        break;
    case 4:
        if (F32_DWCi_ProcessRecvMatchCommand(0x61c) == 3) {
            if (((s32 (*)(void))DWCi_StopMeshMaking)() == 1) {
                ((void (*)(u32))DWCi_SetMatchStatus)(1);
                break;
            }
            if (F32_DWCi_ProcessRecvMatchCommand(0x798) != 0) {
                if (src == F32_DWCi_ProcessRecvMatchCommand(0x67c) && ((BOOL (*)(u32, u32))gpIsBuddy)(F32_DWCi_ProcessRecvMatchCommand(0), src)) {
                    U8_DWCi_ProcessRecvMatchCommand(0x7b6) = 1;
                    U8_DWCi_ProcessRecvMatchCommand(0x62b) = 0;
                    F32_DWCi_ProcessRecvMatchCommand(0x644) = 12000;
                    now = OS_GetTick();
                    F64_DWCi_ProcessRecvMatchCommand(0x648) = now;
                }
            } else if (src == F32_DWCi_ProcessRecvMatchCommand(0x67c)) {
                now = OS_GetTick();
                F64_DWCi_ProcessRecvMatchCommand(0x648) = now;
                U8_DWCi_ProcessRecvMatchCommand(0x628) = 0;
                if (U8_DWCi_ProcessRecvMatchCommand(0x15) == 0) {
                    DWCi_ClearNewNodeInfo();
                    ((void (*)(u32))DWCi_SetMatchStatus)(2);
                    S32(0x5e4) = 1;
                    now = OS_GetTick();
                    F64_DWCi_ProcessRecvMatchCommand(0x5e8) = now;
                } else if (U8_DWCi_ProcessRecvMatchCommand(0x15) == 1) {
                    DWCi_ClearNewNodeInfo();
                    ((void (*)(s32, s32, s32))DWCi_SendResvCommandToFriend)(1, 0, 0);
                } else if (U8_DWCi_ProcessRecvMatchCommand(0x15) == 3) {
                    U8_DWCi_ProcessRecvMatchCommand(0x7b6) = 1;
                    U8_DWCi_ProcessRecvMatchCommand(0x62b) = 0;
                    F32_DWCi_ProcessRecvMatchCommand(0x644) = 12000;
                    now = OS_GetTick();
                    F64_DWCi_ProcessRecvMatchCommand(0x648) = now;
                }
            }
        }
        break;
    case 5:
        if (U8_DWCi_ProcessRecvMatchCommand(0x18) != 0 && src == F32_DWCi_ProcessRecvMatchCommand(0x5dc)) {
            if (((s32 (*)(void))DWCi_StopMeshMaking)() == 1) {
                ((void (*)(u32))DWCi_SetMatchStatus)(1);
                break;
            }
            if (U8_DWCi_ProcessRecvMatchCommand(0x14) == 2 && ((s32 (*)(void))DWCi_IsNewNodeInfoValid)() == 1 && ((BOOL (*)(u32, u32))DWCi_GetConnectionEntryByProfileId)(F32_DWCi_ProcessRecvMatchCommand(0x554), 0) && src == F32_DWCi_ProcessRecvMatchCommand(0x554)) {
                ((void (*)(u32))gt2CloseAllConnectionsHard)(*(u32 *)F32_DWCi_ProcessRecvMatchCommand(4));
            }
            if (((BOOL (*)(u32))DWCi_CancelPreConnectedServerProcess)(src) == 0) {
                return 0;
            }
        }
        break;
    case 6:
        y = data[0];
        w = data[1];
        if (((s32 (*)(void))DWCi_IsNewNodeInfoValid)() == 0) {
            break;
        }
        if (((BOOL (*)(void))DWCi_IsFullmeshTopology)() == 0 && U8_DWCi_ProcessRecvMatchCommand(0x14) == 3 && F32_DWCi_ProcessRecvMatchCommand(0x5a4) == 0) {
            break;
        }
        if (F32_DWCi_ProcessRecvMatchCommand(0x61c) == 1) {
            ((void (*)(u32))DWCi_SetMatchStatus)(5);
        } else if (!((F32_DWCi_ProcessRecvMatchCommand(0x61c) == 5 || F32_DWCi_ProcessRecvMatchCommand(0x61c) == 0xe) && src == F32_DWCi_ProcessRecvMatchCommand(0x5dc))) {
            break;
        }
        U8_DWCi_ProcessRecvMatchCommand(0x6d8) = 0xff;
        sa.addr = y;
        sa.port = (u8)(w >> 8) | ((w << 8) & 0xff00);
        U8_DWCi_ProcessRecvMatchCommand(0x610) = 1;
        ((void (*)(s32, s32, void *, void *))DWCi_NNCompletedCallback)(0, ((s32 (*)(u32))gt2GetSocketSOCKET)(*(u32 *)F32_DWCi_ProcessRecvMatchCommand(4)), &sa, CTX() + 0x610);
        F64_DWCi_ProcessRecvMatchCommand(0x608) = 0;
        break;
    case 7:
        if (((s32 (*)(void))DWCi_StopMeshMaking)() == 1) {
            ((void (*)(u32))DWCi_SetMatchStatus)(1);
        }
        if (F32_DWCi_ProcessRecvMatchCommand(0x61c) == 1 && src == ((DWCNodeInfo * (*)(s32))DWCi_NodeInfoList_GetByIndex)(0)->profileId) {
            y = data[0];
            b1 = data[1];
            if (F32_DWCi_ProcessRecvMatchCommand(0x57c) == 0) {
                F32_DWCi_ProcessRecvMatchCommand(0x788) = 0;
                if (((BOOL (*)(void))DWCi_IsFullmeshTopology)()) {
                    F32_DWCi_ProcessRecvMatchCommand(0x554) = y;
                    U8_DWCi_ProcessRecvMatchCommand(0x56a) = b1;
                } else {
                    F32_DWCi_ProcessRecvMatchCommand(0x57c) = y;
                }
                if (F32_DWCi_ProcessRecvMatchCommand(0x778) != 0) {
                    ((UnkCb_02095110)F32_DWCi_ProcessRecvMatchCommand(0x778))(DWCi_GetFriendListIndex(y), F32_DWCi_ProcessRecvMatchCommand(0x77c));
                }
            }
        }
        break;
    case 9:
        x = ((s32 (*)(void))DWCi_GetNodeCount)();
        e = ((DWCNodeInfo * (*)(s32))DWCi_NodeInfoList_GetByIndex)(x - 1 - U8_DWCi_ProcessRecvMatchCommand(0x620));
        if (F32_DWCi_ProcessRecvMatchCommand(0x61c) == 0x10 && e != NULL && e->profileId == data[0]) {
            U8_DWCi_ProcessRecvMatchCommand(0x620)++;
            DWCi_PostProcessConnection(0);
        }
        break;
    case 8:
        if (F32_DWCi_ProcessRecvMatchCommand(0x61c) == 1 && src == F32_DWCi_ProcessRecvMatchCommand(0x554)) {
            DWCNodeInfo *p;
            h0 = data[0];
            p = &PEER(0x554);
            h2 = data[2];
            if (DWCi_GetGT2ConnectionByAid(h2)) {
                v48 = h0;
                ((s32 (*)(s32, u32, u32, u16, void *, s32))DWCi_SendMatchCommand)(9, src, p->publicIp, p->publicPort, &v48, 1);
                if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                    return 0;
                }
                break;
            }
            PEER(0x57c) = PEER(0x554);
            p->profileId = h0;
            p->aid = h2;
            p->publicIp = data[3];
            p->publicPort = data[4];
            p->localIp = data[5];
            p->localPort = data[6];
            p->hasPrivateAddress = data[7];
            __memcpy(&p->attemptUserData, &data[8], 4);
            ((void (*)(u32))DWCi_SetMatchStatus)(5);
            F32_DWCi_ProcessRecvMatchCommand(0x644) = 0;
            F32_DWCi_ProcessRecvMatchCommand(0x638) = 0;
            ((s32 (*)(u32, u32, void *))DWCi_StartNatNegotiation)(0, 0, p);
        }
        break;
    case 10:
        if (F32_DWCi_ProcessRecvMatchCommand(0x61c) == 1 && src == ((DWCNodeInfo * (*)(void))DWCi_NodeInfoList_GetHost)()->profileId) {
            y = data[0];
            b1 = data[1];
            if (y != F32_DWCi_ProcessRecvMatchCommand(0x554) || b1 != U8_DWCi_ProcessRecvMatchCommand(0x56a)) {
                U8_DWCi_ProcessRecvMatchCommand(0x56a) = b1;
                F32_DWCi_ProcessRecvMatchCommand(0x554) = y;
            }
        }
        break;
    case 12:
        if (src == F32_DWCi_ProcessRecvMatchCommand(0x554)) {
            if (U8_DWCi_ProcessRecvMatchCommand(0x15) == 0 || U8_DWCi_ProcessRecvMatchCommand(0x15) == 1) {
                if (((BOOL (*)(u32))DWCi_CancelPreConnectedClientProcess)(src) == 0) {
                    return 0;
                }
            } else if (U8_DWCi_ProcessRecvMatchCommand(0x14) == 3) {
                F32_DWCi_ProcessRecvMatchCommand(0x680) = src;
                DWCi_CloseAllConnections();
                ((void (*)(u32))DWCi_RestartFromCancel)(0);
            }
        }
        break;
    case 13:
    case 14:
    case 15:
        if (((BOOL (*)(u32, u32, u32))DWCi_ProcessCancelMatchSynCommand)(src, cmd, data[0]) == 0) {
            return 0;
        }
        break;
    case 16:
        e = ((DWCNodeInfo * (*)(void))DWCi_NodeInfoList_GetHost)();
        if (e == NULL) {
            return 1;
        }
        if (src != e->profileId) {
            return 1;
        }
        saved = U8_DWCi_ProcessRecvMatchCommand(0x629);
        U8_DWCi_ProcessRecvMatchCommand(0x629) = 1;
        for (i = 0; i < len; i++) {
            e = ((DWCNodeInfo * (*)(u32))DWCi_NodeInfoList_GetByProfileId)(data[i]);
            if (e == NULL && F32_DWCi_ProcessRecvMatchCommand(0x57c) == GetWord(data, i)) {
                DWCi_CloseConnectionHardByAid(U8_DWCi_ProcessRecvMatchCommand(0x592));
                F32_DWCi_ProcessRecvMatchCommand(0x57c) = 0;
            } else if (e != NULL) {
                DWCi_CloseConnectionHardByAid(e->aid);
            }
        }
        U8_DWCi_ProcessRecvMatchCommand(0x629) = saved;
        break;
    case 0x40:
        if (((s32 (*)(void))DWCi_IsNewNodeInfoValid)() == 0) {
            break;
        }
        if (src == F32_DWCi_ProcessRecvMatchCommand(0x554)) {
            ((s32 (*)(s32, u32, u32, u16, void *, s32))DWCi_SendMatchCommand)(0x41, src, a2, a3, 0, 0);
            if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                return 0;
            }
        }
        break;
    case 0x41:
        break;
    case 0x52:
        if (U8_DWCi_ProcessRecvMatchCommand(0xd) == 0) {
            break;
        }
        if (((BOOL (*)(void))DWCi_IsSelfHost)()) {
            return 0;
        }
        x = ((s32 (*)(u32, u32))DWCi_GetAidFromProfileId)(F32_DWCi_ProcessRecvMatchCommand(0x678), 1);
        if (x == 0xff) {
            return 0;
        }
        if (((s32 (*)(u32, u32))DWCi_GetAidFromProfileId)(src, 1) == 0xff) {
            return 0;
        }
        flag = FALSE;
        if (src == ((DWCNodeInfo * (*)(s32))DWCi_NodeInfoList_GetByIndex)(0)->profileId) {
            flag = (F32_DWCi_ProcessRecvMatchCommand(0x788) & (1 << x)) ? TRUE : FALSE;
        }
        ((s32 (*)(s32, u32, u32, u16, void *, s32))DWCi_SendMatchCommand)((u8)(flag ? 0x53 : 0x54), src, a2, a3, 0, 0);
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            return 0;
        }
        now = OS_GetTick();
        F64_DWCi_ProcessRecvMatchCommand(0x670) = now;
        if (flag && F32_DWCi_ProcessRecvMatchCommand(0x61c) == 0xa) {
            ((void (*)(u32))DWCi_SetMatchStatus)(1);
            DWCi_ResetAllLastRecvTicks();
        }
        break;
    case 0x53:
        if (U8_DWCi_ProcessRecvMatchCommand(0xd) == 0 || ((BOOL (*)(void))DWCi_IsSelfHost)() == 0) {
            break;
        }
        x = ((s32 (*)(u32, u32))DWCi_GetAidFromProfileId)(src, 1);
        if (x == 0xff) {
            return 0;
        }
        F32_DWCi_ProcessRecvMatchCommand(0x788) |= 1 << x;
        ((s32 (*)(s32, u32, u32, u16, void *, s32))DWCi_SendMatchCommand)(0x53, src, a2, a3, 0, 0);
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            return 0;
        }
        break;
    case 0x54:
        if (U8_DWCi_ProcessRecvMatchCommand(0xd) == 0) {
            break;
        }
        x = DWCi_NodeInfoList_GetCount();
        if (++U8_DWCi_ProcessRecvMatchCommand(0x79d) > x * 5) {
            DWC_CloseAllConnectionsHard();
            break;
        }
        now = OS_GetTick();
        F64_DWCi_ProcessRecvMatchCommand(0x670) = now;
        break;
    case 0x55:
        CTX();
        break;
    case 0x70:
        DWCi_UpdateServerBrowserAsync(0);
        DWCi_ResetPolling();
        ((void (*)(u32))DWCi_SetMatchStatus)(0xc);
        break;
    case 0x82:
        b1 = data[1];
        b2 = data[2];
        if (((DWCNodeInfo * (*)(u32))DWCi_NodeInfoList_GetByProfileId)(data[0]) == NULL) {
            break;
        }
        if (DWCi_GetHostState() == 2) {
            b3 = data[3];
            if (b1 != 1) {
                ((void (*)(u32, u32, u32))DWCi_UpdateSuspendBitmap)(b3, b2, 1);
            }
        } else if (DWCi_GetHostState() == 1 && b1 != 0) {
            if (len == 2) {
                if (U8_DWCi_ProcessRecvMatchCommand(0x30) == 1) {
                    break;
                }
                U8_DWCi_ProcessRecvMatchCommand(0x30) = 1;
                F64_DWCi_ProcessRecvMatchCommand(0x7cc) = 8000;
                now = OS_GetTick();
                F64_DWCi_ProcessRecvMatchCommand(0x20) = now;
            } else {
                U8_DWCi_ProcessRecvMatchCommand(0x30) = 1;
                v = data[3];
                F32_DWCi_ProcessRecvMatchCommand(0x1c) = v;
            }
        }
        break;
    case 0x83:
        ((void (*)(const u32 *))DWCi_ProcessAidBitmapCommand)(data);
        break;
    }
    return 1;
}

#define F32_DWCi_CheckResvCommand(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_CheckResvCommand(s32 a0, u32 a1, u16 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    s32 ret;
    *(u8 *)(DWCi_GetMatchCnt() + 0x7b4) = 1;
    switch (DWCi_GetHostState()) {
    case 1:
        if (((BOOL (*)(s32))DWCi_NodeInfoList_IsUnconnected)(a0)) {
            if (F32_DWCi_CheckResvCommand(0x5a4) == 0) {
            if (F32_DWCi_CheckResvCommand(0x61c) == 1) {
                if (F32_DWCi_CheckResvCommand(0x57c) == 0) {
                    u64 v;
                    u8 *p;
                    F32_DWCi_CheckResvCommand(0x5a4) = 1;
                    DWCi_ClearStoppedMeshInfo();
                    ret = 2;
                    v = OS_GetTick();
                    p = (u8 *)DWCi_GetMatchCnt();
                    *(u32 *)(p + 0x768) = (u32)v;
                    *(u32 *)(p + 0x76c) = (u32)(v >> 32);
                } else {
                    ret = 4;
                }
            } else {
                ret = 4;
            }
        } else if (F32_DWCi_CheckResvCommand(0x61c) == 3) {
            s32 *e = ((s32 * (*)(void))DWCi_NodeInfoList_GetSelf)();
            if (a0 == F32_DWCi_CheckResvCommand(0x554)) {
                if (*e < a0) {
                    u64 v;
                    u8 *p;
                    ret = 2;
                    v = OS_GetTick();
                    p = (u8 *)DWCi_GetMatchCnt();
                    *(u32 *)(p + 0x768) = (u32)v;
                    *(u32 *)(p + 0x76c) = (u32)(v >> 32);
                } else {
                    ret = 0xff;
                }
            } else {
                ret = 4;
            }
        } else {
            ret = 4;
        }
        } else {
            ret = 3;
            *(u8 *)(DWCi_GetMatchCnt() + 0x7b4) = 0x14;
        }
        break;
    case 0:
    case 2:
        ret = DWCi_CheckResvCommandFromNewClient(a0, a1, a2, a3, s0, s1, s2, s3);
        break;
    }
    return ret;
}

#define F32_DWCi_CheckResvCommandFromNewClient(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F16_DWCi_CheckResvCommandFromNewClient(o) (*(u16 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_CheckResvCommandFromNewClient(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_CheckResvCommandFromNewClient(u32 a0, u32 a1, u32 a2, s32 a3, s32 a4, u32 a5, u32 a6, s32 a7) {
    s32 ret;
    if (DWCi_IsMatchLocked()) {
        F8_DWCi_CheckResvCommandFromNewClient(0x7b4) = 0x13;
        return 3;
    }
    if (a7 != 0) {
        F8_DWCi_CheckResvCommandFromNewClient(0x7b4) = 0x18;
        return 3;
    }
    if (a4 == 0) {
        if ((a3 == 0 && F8_DWCi_CheckResvCommandFromNewClient(0x15) != 0) || (a3 == 1 && F8_DWCi_CheckResvCommandFromNewClient(0x15) != 1) || (a3 == 3 && F8_DWCi_CheckResvCommandFromNewClient(0x15) != 2)) {
            F8_DWCi_CheckResvCommandFromNewClient(0x7b4) = 0x12;
            return 3;
        }
        if (F8_DWCi_CheckResvCommandFromNewClient(0x15) == 1) {
            if (!gpIsBuddy((u8 **)(*(u32 *)DWCi_GetMatchCnt()), a0) || DWCi_GetFriendListIndex(a0) == -1) {
                return 0xff;
            }
            if (!DWCi_IsProfileIdInMatchFriends(a0)) {
                F8_DWCi_CheckResvCommandFromNewClient(0x7b4) = 0x15;
                return 3;
            }
        } else if (F8_DWCi_CheckResvCommandFromNewClient(0x15) == 2) {
            if (!gpIsBuddy((u8 **)(*(u32 *)DWCi_GetMatchCnt()), a0) || DWCi_GetFriendListIndex(a0) == -1) {
                return 0xff;
            }
        }
    }
    {
        u8 *w = (u8 *)DWCi_GetMatchCnt();
        if (w[0x17] + 1 == ((s32 (*)(void))DWCi_GetNumConnectionHost)()) {
            ret = 3;
            F8_DWCi_CheckResvCommandFromNewClient(0x7b4) = 0x10;
        } else if (F32_DWCi_CheckResvCommandFromNewClient(0x61c) == 0x16) {
            ret = 4;
        } else if (DWC_GetSuspendMatch() || F32_DWCi_CheckResvCommandFromNewClient(0x48) != 0) {
            ret = 3;
            F8_DWCi_CheckResvCommandFromNewClient(0x7b4) = 0x11;
        } else if (a5 != F32_DWCi_CheckResvCommandFromNewClient(0x7b0)) {
            ret = 3;
            F8_DWCi_CheckResvCommandFromNewClient(0x7b4) = 0x12;
        } else if (DWCi_NodeInfoList_GetByProfileId(a0)) {
            ret = 0xff;
        } else if (!((F32_DWCi_CheckResvCommandFromNewClient(0x61c) == 0xd || F32_DWCi_CheckResvCommandFromNewClient(0x61c) == 2 || F32_DWCi_CheckResvCommandFromNewClient(0x61c) == 3) &&
                     (F32_DWCi_CheckResvCommandFromNewClient(0x5d8) != 0 || F16_DWCi_CheckResvCommandFromNewClient(0x5d4) != 0) && (a1 != 0 || a2 != 0))) {
            if (F32_DWCi_CheckResvCommandFromNewClient(0x61c) == 0xe && a0 == F32_DWCi_CheckResvCommandFromNewClient(0x5dc)) {
                ret = 0xff;
            } else {
                ret = 4;
            }
        } else {
            if (F8_DWCi_CheckResvCommandFromNewClient(0x14) != 2 && F32_DWCi_CheckResvCommandFromNewClient(0x67c) != 0) {
                if (a0 == F32_DWCi_CheckResvCommandFromNewClient(0x67c)) {
                    if ((s32)F32_DWCi_CheckResvCommandFromNewClient(0x678) < (s32)a0) {
                        ret = 2;
                    } else {
                        ret = 0xff;
                    }
                    goto done;
                } else {
                    ret = 3;
                    F8_DWCi_CheckResvCommandFromNewClient(0x7b4) = 0x17;
                    goto done;
                }
            }
            ret = 2;
        }
    }
done:
    if (ret == 2) {
        if (F32_DWCi_CheckResvCommandFromNewClient(0x7b8) != 0) {
            if (!((UnkFn_02095f2c)F32_DWCi_CheckResvCommandFromNewClient(0x7b8))(a6, F32_DWCi_CheckResvCommandFromNewClient(0x7c0))) {
                F8_DWCi_CheckResvCommandFromNewClient(0x7b4) = 0x16;
                return 3;
            }
        }
        if (DWCi_GetHostState() == 0) {
            DWCi_ChangeToServer(1);
        }
    }
    return ret;
}

#define F32_DWCi_AcceptReservation(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_AcceptReservation(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_AcceptReservation(u32 a0) {
    u32 buf[16];
    s32 *me;
    s32 i;
    s32 r;
    if (F8_DWCi_AcceptReservation(0x18) != 0 && a0 == F32_DWCi_AcceptReservation(0x5dc)) {
        return 0;
    }
    F8_DWCi_AcceptReservation(0x18) = 1;
    F32_DWCi_AcceptReservation(0x5dc) = a0;
    F32_DWCi_AcceptReservation(0x638) = 0;
    F32_DWCi_AcceptReservation(0x644) = 0;
    qr2_send_statechanged((UnkStruct_020b0b84 *)F32_DWCi_AcceptReservation(0x10));
    F32_DWCi_AcceptReservation(0x67c) = 0;
    r = DWCi_NodeInfoList_GetFreeAid();
    F8_DWCi_AcceptReservation(0x56a) = r;
    if (F32_DWCi_AcceptReservation(0x5a4) == 0) {
        buf[0] = F32_DWCi_AcceptReservation(0x554);
        buf[1] = F8_DWCi_AcceptReservation(0x56a);
        me = ((s32 * (*)(void))DWCi_NodeInfoList_GetSelf)();
        for (i = 0; i < DWCi_NodeInfoList_GetCount(); i++) {
            DWCMatchSynNode *e = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByIndex(i);
            if (*me != e->aidAndPrivate) {
                r = DWCi_SendMatchCommand(7, e->aidAndPrivate, e->profileId, (*(u16 *)&e->localIp), buf, 2);
                if (r != 0) {
                    return r;
                }
            }
        }
    }
    return 0;
}

void DWCi_HandleMatchCommandError(s32 p0) {
    s32 t0 = DWCi_GetMatchCnt();
    if (*(u8 *)((u8 *)t0 + 0x15) == 0) {
        DWCi_HandleSBError(p0);
        return;
    }
    DWCi_HandleGPError_dwc_match(p0);
}

s32 DWCi_SendResvCommand(u32 a0, s32 a1) {
    u32 arr[16];
    u32 x = 0;
    u32 y = 0;
    u64 t;
    DWCNodeInfo *e;
    u32 f;

    if (a1 != 0 || (F32(0x5d8) == 0 && F16(0x5d4) == 0)) {
        F32(0x638) = 1;
        t = OS_GetTick();
        F64(0x63c) = t;
        F32(0x67c) = 0;
        return 0;
    }
    if (F8(0x15) == 0) {
        x = F32(0x558);
        y = F16(0x560);
        F32(0x67c) = a0;
    } else {
        F32(0x67c) = a0;
        if (!gpIsBuddy((u8 **)*(u32 *)((u8 * (*)(void))DWCi_GetMatchCnt)(), a0)) {
            x = F32(0x558);
            y = F16(0x560);
        }
    }
    if (F8(0x15) == 3 || (F32(0x798) != 0 && gpIsBuddy((u8 **)*(u32 *)((u8 * (*)(void))DWCi_GetMatchCnt)(), a0))) {
        F8(0x7b6) = 0;
        F32(0x644) = 30000;
    } else {
        F8(0x7b6) = 5;
        F32(0x644) = 12000;
    }
    t = OS_GetTick();
    F64(0x648) = t;
    F32(0x638) = 0;
    e = ((DWCNodeInfo * (*)(void))DWCi_NodeInfoList_GetSelf)();
    arr[0] = F8(0x15);
    arr[1] = e->publicIp;
    arr[2] = e->publicPort;
    arr[3] = e->localIp;
    arr[4] = e->localPort;
    arr[5] = e->hasPrivateAddress;
    arr[6] = F32(0x798);
    arr[7] = F32(0x7b0);
    arr[8] = F32(0x7bc);
    F32(0x634) = DWCi_GetMathRand32(-2) + 1;
    arr[9] = F32(0x634);
    f = 0;
    if (F32(0x5a4) != 0) {
        f = 1;
    }
    arr[10] = f;
    return ((s32 (*)(s32, u32, u32, u32, u32 *, s32))DWCi_SendMatchCommand)(1, a0, x, y, arr, 0xb);
}

#define S32_DWCi_SendResvCommandToFriend(o) (*(s32 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + (o)))

s32 DWCi_SendResvCommandToFriend(s32 a0, s32 a1, s32 a2) {
    GPBuddyStatus info;
    u32 idx;
    BOOL found = FALSE;
    s32 h;
    s32 i;
    u32 err;
    u64 t;

    if (a1 == 0) {
        F8(0x621)++;
        F8(0x621) = F8(0x621) % S32_DWCi_SendResvCommandToFriend(0x6d4);
    }
    F8(0x14) = 3;
    for (i = 0; i < S32_DWCi_SendResvCommandToFriend(0x6d4);) {
        h = DWC_GetGsProfileId((FriendRoster *)DWCi_GetUserData(),
                          &((DWCFriendData *)F32(0x68c))[(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x694)[F8(0x621)]]);
        if (h != 0 && h != -1) {
            if (((BOOL (*)(DWCFriendData *))DWCi_Acc_IsValidFriendData)(&((DWCFriendData *)F32(0x68c))[(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x694)[F8(0x621)]]) &&
                !DWCi_NodeInfoList_GetByProfileId(h)) {
                err = gpGetBuddyIndex((u8 **)*(u32 *)((u8 * (*)(void))DWCi_GetMatchCnt)(), h, &idx);
                err |= gpGetBuddyStatus((u8 **)*(u32 *)((u8 * (*)(void))DWCi_GetMatchCnt)(), idx, &info);
                if (!DWCi_IsBuddyStatusLocked((u8 *)&info) && err == 0 && info.status == 4) {
                    found = TRUE;
                    break;
                }
            }
        }
        i++;
        F8(0x621) = (i + F8(0x621)) % S32_DWCi_SendResvCommandToFriend(0x6d4);
    }
    if (found) {
        if (h == a2) {
            a0 = 1;
        }
        DWCi_ClearNewNodeInfo();
        F8(0x56a) = 0xff;
        F32(0x554) = h;
        return DWCi_SendResvCommand(h, a0);
    }
    F32(0x644) = 3000;
    t = OS_GetTick();
    F64(0x648) = t;
    F32(0x638) = 0;
    return 0;
}

#define F32_DWCi_RetryReserving(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_RetryReserving(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_RetryReserving(u32 a0) {
    u64 v;
    u8 *p;
    F32_DWCi_RetryReserving(0x67c) = 0;
    F8_DWCi_RetryReserving(0x628) = 0;
    v = OS_GetTick();
    p = (u8 *)DWCi_GetMatchCnt();
    *(u32 *)(p + 0x648) = (u32)v;
    *(u32 *)(p + 0x64c) = (u32)(v >> 32);
    DWCi_ClearNewNodeInfo();
    if (F32_DWCi_RetryReserving(0x798) != 0) {
        DWCi_SetMatchStatus(0xc);
        if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(0))) {
            return FALSE;
        }
    } else if (F8_DWCi_RetryReserving(0x15) == 0) {
        DWCi_SetMatchStatus(2);
        if (a0 != 0) {
            F32_DWCi_RetryReserving(0x5e4) = 1;
            v = OS_GetTick();
            p = (u8 *)DWCi_GetMatchCnt();
            *(u32 *)(p + 0x5e8) = (u32)v;
            *(u32 *)(p + 0x5ec) = (u32)(v >> 32);
        } else if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(0))) {
            return FALSE;
        }
    } else if (F8_DWCi_RetryReserving(0x15) == 1) {
        DWCi_SendResvCommandToFriend(1, 0, a0);
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            return FALSE;
        }
    } else if (F8_DWCi_RetryReserving(0x15) == 3) {
        DWCi_StopMatchingWithError(6, -80410);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

s32 DWCi_CancelReservation(void) {
    DWCMatchControl *a;
    DWCMatchControl *b;
    DWCMatchControl *c;
    s32 r;
    if (!((BOOL (*)(void))DWCi_IsNewNodeInfoValid)()) {
        return 0;
    }
    a = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
    b = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
    c = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
    r = DWCi_SendMatchCommand(5, a->peer.profileId, b->peer.publicIp, c->peer.publicPort, 0, 0);
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->requestedProfileId = 0;
    return r;
}

#define F32_DWCi_StartHostCancel(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_StartHostCancel(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_StartHostCancel(u32 a0, u32 a1) {
    s32 i;
    if (((BOOL (*)(void))DWCi_IsNewNodeInfoValid)()) {
        DWCi_ClearNewNodeInfo();
    }
    F8_DWCi_StartHostCancel(0x6d8) = 0xff;
    if (F32_DWCi_StartHostCancel(0x618) != 0) {
        ((void (*)(u32))NNCancel)(F32_DWCi_StartHostCancel(0x618));
        F32_DWCi_StartHostCancel(0x618) = 0;
    }
    F32_DWCi_StartHostCancel(0x67c) = 0;
    if (DWCi_GetHostState() == 2) {
        F8_DWCi_StartHostCancel(0x18) = 0;
        F32_DWCi_StartHostCancel(0x5dc) = 0;
        DWCi_SetMatchStatus(0x11);
        F32_DWCi_StartHostCancel(0x654) = 0;
        *(u16 *)(DWCi_GetMatchCnt() + 0x632) = 0;
        DWCi_CloseConnectionByProfileId((void *)a0);
        for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
            if (!DWCi_SendCancelMatchSynCommand(*((u32 * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i), 0xd)) {
                return FALSE;
            }
        }
        if (DWCi_NodeInfoList_GetCount() == 1) {
            DWCi_RestartFromCancel(a1);
        }
    } else {
        DWCi_StopMeshMaking();
    }
    return TRUE;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_CancelPreConnectedServerProcess(s32 a) {
    s32 mode = 2;
    if ((((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType == 0 || ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchType == 1) && ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isEstablished == 0) {
        mode = 1;
    }
    DWCi_StartHostCancel(a, mode);
}

#define F32_DWCi_CancelPreConnectedClientProcess(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_CancelPreConnectedClientProcess(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_CancelPreConnectedClientProcess(void) {
    s32 ret = 1;
    if (F32_DWCi_CancelPreConnectedClientProcess(0x798) != 0 || F8_DWCi_CancelPreConnectedClientProcess(0x15) == 3) {
        if (DWCi_NodeInfoList_GetCount() > 1) {
            DWCi_CloseAllConnections();
        }
        if (F32_DWCi_CancelPreConnectedClientProcess(0x798) != 0) {
            DWCi_StopMatchingWithError(0x15, -80432);
        } else {
            DWCi_StopMatchingWithError(0x15, -80430);
        }
        return 0;
    }
    if (DWCi_StopMeshMaking() == 1) {
        return ret;
    }
    if (F32_DWCi_CancelPreConnectedClientProcess(0x57c) != 0) {
        F32_DWCi_CancelPreConnectedClientProcess(0x57c) = 0;
    }
    if (F32_DWCi_CancelPreConnectedClientProcess(0x618) != 0) {
        ((void (*)(u32))NNCancel)(F32_DWCi_CancelPreConnectedClientProcess(0x618));
        F32_DWCi_CancelPreConnectedClientProcess(0x618) = 0;
    }
    if ((DWCi_IsFullmeshTopology() && F8_DWCi_CancelPreConnectedClientProcess(0x62f) != 0) || (((BOOL (*)(void))DWCi_IsNewNodeInfoValid)() && ((BOOL (*)(u32, u32))DWCi_GetConnectionEntryByProfileId)(F32_DWCi_CancelPreConnectedClientProcess(0x554), 1)) ||
        DWCi_NodeInfoList_GetCount() > 1) {
        DWCi_CloseAllAndRestart();
    } else {
        DWCi_SetMatchStatus(3);
        ret = DWCi_RetryReserving(0);
    }
    return ret;
}

void DWCi_PostProcessConnection(u32 a0) {
    switch (a0) {
    case 0:
        if (DWCi_IsFullmeshTopology()) {
            DWCi_RequestNextClientLink();
        } else {
            ((void (*)(void))DWCi_StartMatchSync)();
        }
        break;
    case 1:
        ((void (*)(u32))DWCi_SetMatchStatus)(1);
        if (F8(0x14) == 3) {
            F32(0x680) = F32(0x554);
        }
        break;
    case 2: {
        u32 v = 1;
        ((void (*)(u32))DWCi_SetMatchStatus)(1);
        if (((s32 (*)(void))DWCi_StopMeshMaking)() == 1) {
            DWCi_ClearStoppedMeshInfo();
            break;
        }
        DWCi_SetHostState(v);
        F8(0x14) = 3;
        if (F8(0x15) == 0 || F8(0x15) == 1) {
            F8(0x18) = 1;
            F32(0x5dc) = F32(0x678);
        }
        DWCi_ResetPolling();
        if (!DWCi_IsFullmeshTopology()) {
            break;
        }
        if (DWCi_IsNodeInfoValid(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x57c)) {
            u32 x;
            s32 r;
            u8 *w;
            UnkDesc_02096960 *d;
            w = ((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x554;
            x = *(u32 *)w;
            DWCi_NodeInfoList_AddFront((DWCNode *)w);
            *(UnkDesc_02096960 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x554) = *(UnkDesc_02096960 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x57c);
            d = (UnkDesc_02096960 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x554);
            r = DWCi_SendMatchCommand(9, d->unk0, d->unk4, d->unkC, &x, 1);
            DWCi_ClearNodeInfo((s32)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x57c));
            if (((BOOL (*)(s32))DWCi_HandleMatchCommandError)(r)) {
                return;
            }
        }
        F8(0x62f) = 1;
        break;
    }
    case 3: {
        s32 flag;
        F8(0xd) = 1;
        flag = 1;
        DWCi_AddNewNodesOnComplete();
        F32(0x798) = 0;
        ((void (*)(u32))qr2_send_statechanged)(F32(0x10));
        if (F32(0x680) != 0) {
            flag = 0;
        }
        ((UnkFn_02096960)F32(0x770))(0, 0, flag, 0, DWCi_GetFriendListIndex(F32(0x680)), F32(0x774));
        DWCi_FreeNatNegotiation();
        if (F8(0x14) == 2) {
            DWCi_SetMatchGPStatus(-1);
            if (((BOOL (*)(void))DWCi_HandleGPError_dwc_match)()) {
                return;
            }
            ((void (*)(u32))DWCi_SetMatchStatus)(0xd);
        } else {
            DWCi_SetMatchGPStatus(2);
            ((void (*)(u32))DWCi_SetMatchStatus)(1);
        }
        F32(0x680) = 0;
        F8(0x62a) = 0;
        DWCi_ResetAllLastRecvTicks();
        break;
    }
    }
    if (F32(0x5e0) != 0) {
        ((void (*)(u32))ServerBrowserClear)(F32(0x5e0));
        F64(0x5f0) = 0;
    }
}

void DWCi_AddNewNodesOnComplete(void) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t0 + 0x5f9) = 0;
    s32 t1 = ((s32 (*)())DWCi_IsFullmeshTopology)(t0, 0x5f9, 0);
    if (t1 != 0) {
        DWCi_AddNewNodesFullmesh();
        return;
    }
    DWCi_AddNewNodes();
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_AddNewNodes(void) {
    DWCNode *p;
    DWCNode *q;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->role == 2) {
        if (((BOOL (*)(void))DWCi_IsNewNodeInfoValid)()) {
            DWCi_NodeInfoList_AddBack((DWCNode *)&((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->peer.profileId);
            DWCi_ClearNewNodeInfo();
        }
        return;
    }
    if (DWCi_NodeInfoList_GetCount() == 1) {
        DWCi_NodeInfoList_AddFront((DWCNode *)&((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->peer.profileId);
        DWCi_ClearNewNodeInfo();
        return;
    }
    p = &((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->nextPeer;
    if (p->profileId != 0) {
        q = (DWCNode *)DWCi_NodeInfoList_GetByProfileId(p->profileId);
        if (q != NULL) {
            DWCi_CloseConnectionHardByAid(q->aid);
        }
        q = DWCi_NodeInfoList_GetByAid(p->aid);
        if (q != NULL) {
            DWCi_CloseConnectionHardByAid(q->aid);
        }
        DWCi_NodeInfoList_AddBack(p);
        p->profileId = 0;
    }
}

void DWCi_AddNewNodesFullmesh(void) {
    DWCi_AddNewNodes();
    s32 t0 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t0 + 0x62f) = 0;
}

#define F32_DWCi_StartMatchSync(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_StartMatchSync(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_StartMatchSync(void) {
    s32 i;
    s32 ret = 0;
    if (F32_DWCi_StartMatchSync(0x5a4) != 0 || F32_DWCi_StartMatchSync(0x5a8) == 0xf) {
        F8_DWCi_StartMatchSync(0x18) = 0;
        F32_DWCi_StartMatchSync(0x5dc) = 0;
        DWCi_SetMatchStatus(1);
        DWCi_StopMeshMaking();
        return 0;
    }
    F8_DWCi_StartMatchSync(0x18) = 0;
    F32_DWCi_StartMatchSync(0x5dc) = 0;
    if (F8_DWCi_StartMatchSync(0xd) == 0 && DWCi_NodeInfoList_GetCount() == 1) {
        u64 v = OS_GetTick();
        u8 *p = (u8 *)DWCi_GetMatchCnt();
        *(u32 *)(p + 0x7a0) = (u32)v;
        *(u32 *)(p + 0x7a4) = (u32)(v >> 32);
    }
    qr2_send_statechanged((UnkStruct_020b0b84 *)F32_DWCi_StartMatchSync(0x10));
    if (F8_DWCi_StartMatchSync(0x14) == 2) {
        F32_DWCi_StartMatchSync(0x680) = F32_DWCi_StartMatchSync(0x554);
    }
    DWCi_SetMatchStatus(0x13);
    F32_DWCi_StartMatchSync(0x650) = 0;
    for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
        DWCi_SendMatchSynPacket(((DWCMatchSynNode * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i)->attemptUserData[2], 2);
    }
    DWCi_SendMatchSynPacket(F8_DWCi_StartMatchSync(0x56a), 2);
    if (F8_DWCi_StartMatchSync(0x14) != 2) {
        ret = 1;
    }
    return ret;
}

#define F32_DWCi_RequestNextClientLink(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_RequestNextClientLink(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_RequestNextClientLink(void) {
    u32 buf[16];
    DWCNodeInfo self = *(DWCNodeInfo *)(DWCi_GetMatchCnt() + 0x554);
    DWCNodeInfo *me = &self;
    DWCNodeInfo *e;
    u8 idx;
    if (F8_DWCi_RequestNextClientLink(0x620) < ((s32 (*)(void))DWCi_GetNodeCount)() - 1) {
        idx = ((s32 (*)(void))DWCi_GetNodeCount)() - 1 - F8_DWCi_RequestNextClientLink(0x620);
        DWCi_SetMatchStatus(0x10);
        e = (DWCNodeInfo *)DWCi_NodeInfoList_GetByIndex(idx);
        buf[0] = e->profileId;
        buf[1] = idx;
        buf[2] = e->aid;
        buf[3] = e->publicIp;
        buf[4] = e->publicPort;
        buf[5] = e->localIp;
        buf[6] = e->localPort;
        buf[7] = e->hasPrivateAddress;
        buf[8] = (*(u32 *)&e->attemptUserData);
    } else {
        F8_DWCi_RequestNextClientLink(0x620) = 0;
        return DWCi_StartMatchSync();
    }
    if (F32_DWCi_RequestNextClientLink(0x61c) != 0x13) {
        DWCi_SendMatchCommand(8, me->profileId, me->publicIp, me->publicPort, buf, 9);
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            return 0;
        }
        e = (DWCNodeInfo *)DWCi_NodeInfoList_GetByIndex(idx);
        buf[0] = me->profileId;
        buf[1] = me->aid;
        DWCi_SendMatchCommand(10, e->profileId, e->publicIp, e->publicPort, buf, 2);
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            return 0;
        }
        F8_DWCi_RequestNextClientLink(0x6d9) = 0;
    }
    return 0;
}

#define F32_DWCi_DoCancelMatching(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_DoCancelMatching(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_DoCancelMatching(void) {
    BOOL flag;
    F32_DWCi_DoCancelMatching(0x680) = 0;
    flag = FALSE;
    if (F32_DWCi_DoCancelMatching(0x61c) == 0x16) {
        DWCi_FinishCancelMatching();
        return;
    }
    if (DWCi_GetFreeConnectionIndex()) {
        flag = TRUE;
    }
    F8_DWCi_DoCancelMatching(0x62a) = 1;
    if (F8_DWCi_DoCancelMatching(0x14) == 3) {
        if (F32_DWCi_DoCancelMatching(0x618) != 0) {
            ((void (*)(u32))NNCancel)(F32_DWCi_DoCancelMatching(0x618));
            F32_DWCi_DoCancelMatching(0x618) = 0;
        }
        F8_DWCi_DoCancelMatching(0x62a) = 1;
        if (flag) {
            gt2CloseAllConnectionsHard((u8 *)**(u32 **)(DWCi_GetMatchCnt() + 4));
        } else {
            ((void (*)(u32))DWCi_CancelReservation)(0);
            if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                return;
            }
        }
        DWCi_FinishCancelMatching();
        return;
    }
    if (F32_DWCi_DoCancelMatching(0x61c) == 3 || F32_DWCi_DoCancelMatching(0x61c) == 4 || F32_DWCi_DoCancelMatching(0x61c) == 5 || F32_DWCi_DoCancelMatching(0x61c) == 6 || F32_DWCi_DoCancelMatching(0x61c) == 0xe ||
        F32_DWCi_DoCancelMatching(0x61c) == 0xf) {
        if (F32_DWCi_DoCancelMatching(0x67c) != 0) {
            ((void (*)(u32))DWCi_CancelReservation)(0);
            if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                return;
            }
        }
        DWCi_SendCancelToReservedClient();
        if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
            return;
        }
    }
    if (F32_DWCi_DoCancelMatching(0x618) != 0) {
        ((void (*)(u32))NNCancel)(F32_DWCi_DoCancelMatching(0x618));
        F32_DWCi_DoCancelMatching(0x618) = 0;
    }
    if (flag) {
        F8_DWCi_DoCancelMatching(0x62a) = 1;
        gt2CloseAllConnectionsHard((u8 *)**(u32 **)(DWCi_GetMatchCnt() + 4));
    }
    DWCi_FinishCancelMatching();
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_FinishCancelMatching(void) {
    DWCMatchControl *ctx;
    s32 e = 1;
    s32 f;
    s32 r;
    DWCi_SetMatchGPStatus(1);
    if (((BOOL (*)(void))DWCi_HandleGPError_dwc_match)()) {
        return;
    }
    DWCi_CloseMatching();
    if ((void *)((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->newClientProfileId == NULL && ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->role != 2) {
        e = 0;
    }
    f = (void *)((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->newClientProfileId == NULL;
    ctx = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
    r = DWCi_GetFriendListIndex((s32)((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->newClientProfileId);
    ctx->matchedCallback(0, 1, f, e, r, (void *)(u32)((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->matchedParam);
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isCancelling = 0;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

s32 DWCi_SendCancelToReservedClient(void) {
    u32 tmp = 0;
    s32 r = 0;
    DWCMatchControl *a;
    DWCMatchControl *b;
    DWCMatchControl *c;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isReserving != 0 && ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->reservingProfileId != 0 &&
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->reservingProfileId != ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->profileId) {
        a = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
        b = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
        c = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
        r = DWCi_SendMatchCommand(0xc, a->reservingProfileId, b->peer.publicIp, c->peer.publicPort, &tmp, 1);
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->isReserving = 0;
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->reservingProfileId = 0;
        DWCi_ClearNewNodeInfo();
    }
    return r;
}

#define F32_DWCi_RestartFromCancel(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_RestartFromCancel(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_RestartFromCancel(s32 a0) {
    s32 flag;
    if (a0 == 0) {
        DWCi_FinishCancelMatching();
        return;
    }
    DWCi_InitMatchParam(a0);
    if (F8_DWCi_RestartFromCancel(0x15) == 2 || F8_DWCi_RestartFromCancel(0x15) == 3) {
        flag = F32_DWCi_RestartFromCancel(0x680) == 0;
        ((UnkFn_02097090)F32_DWCi_RestartFromCancel(0x770))(0, 1, flag, 0, DWCi_GetFriendListIndex(F32_DWCi_RestartFromCancel(0x680)), F32_DWCi_RestartFromCancel(0x774));
        return;
    }
    if (F8_DWCi_RestartFromCancel(0x15) == 0) {
        if (F8_DWCi_RestartFromCancel(0xd) != 0) {
            flag = F32_DWCi_RestartFromCancel(0x680) == 0;
            ((UnkFn_02097090)F32_DWCi_RestartFromCancel(0x770))(0, 1, flag, 0, DWCi_GetFriendListIndex(F32_DWCi_RestartFromCancel(0x680)), F32_DWCi_RestartFromCancel(0x774));
        }
        if (a0 == 1) {
            DWCi_SetHostState(0);
            DWCi_SetMatchStatus(0x16);
            if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32_DWCi_RestartFromCancel(0x678)))) {
                return;
            }
        }
    } else if (F8_DWCi_RestartFromCancel(0x15) == 1) {
        if (F8_DWCi_RestartFromCancel(0xd) != 0) {
            flag = F32_DWCi_RestartFromCancel(0x680) == 0;
            ((UnkFn_02097090)F32_DWCi_RestartFromCancel(0x770))(0, 1, flag, 0, DWCi_GetFriendListIndex(F32_DWCi_RestartFromCancel(0x680)), F32_DWCi_RestartFromCancel(0x774));
        }
        if (a0 == 1) {
            DWCi_SetHostState(0);
            F32_DWCi_RestartFromCancel(0x798) = 0;
            DWCi_SetMatchStatus(0x16);
            if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32_DWCi_RestartFromCancel(0x678)))) {
                return;
            }
        }
    }
}

void DWCi_CloseAllAndRestart(void) {
    s32 t0 = ((s32 (*)())DWCi_GetMatchCnt)();
    s32 t1 = *(u8 *)((u8 *)t0 + 0x15);
    if (t1 != 2) {
        s32 t2 = ((s32 (*)())DWCi_GetMatchCnt)(t1);
        s32 t3 = *(u8 *)((u8 *)t2 + 0x15);
        if (t3 != 3) {
            ((s32 (*)())DWCi_CloseAllConnections)(t3);
            DWCi_RestartFromCancel(1);
        }
    }
}

s32 DWCi_RestartAfterWaitClose(void) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t0 + 0x18) = 0;
    s32 t1 = DWCi_GetMatchCnt();
    *(u32 *)((u8 *)t1 + 0x5dc) = 0;
    s32 t2 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t2 + 0x629) = 0;
    DWCi_RestartFromCancel(1);
    return 0;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

BOOL DWCi_CloseConnectionByProfileId(void *id) {
    u32 *p;
    BOOL r;
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->newClientProfileId = (int)id;
    p = ((u32 * (*)(void *, s32))DWCi_GetConnectionEntryByProfileId)(id, 0);
    if (p != NULL) {
        DWCMatchControl *o = ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)();
        r = TRUE;
        o->closingMode = r;
        gt2CloseConnectionHard(*p);
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->closingMode = 0;
        DWCi_NodeInfoList_RemoveByProfileId((u32)id);
    } else {
        DWCi_NodeInfoList_RemoveByProfileId((u32)id);
        r = FALSE;
    }
    return r;
}

void DWCi_CloseAllConnections(void) {
    s32 t0 = ((s32 (*)())DWCi_GetMatchCnt)();
    *(u8 *)((u8 *)t0 + 0x629) = 1;
    s32 t1 = ((s32 (*)())DWCi_GetMatchCnt)(t0, 1);
    gt2CloseAllConnectionsHard((u8 *)(*(u32 *)*(u32 *)((u8 *)t1 + 0x4)));
    s32 t2 = ((s32 (*)())DWCi_GetMatchCnt)();
    *(u8 *)((u8 *)t2 + 0x629) = 0;
}

#define F32_DWCi_CloseClientsExcept(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8_DWCi_CloseClientsExcept(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_CloseClientsExcept(u32 mask) {
    u32 kick[32];
    u32 keep[32];
    BOOL self;
    BOOL ret;
    int nm;
    int nk;
    s32 i;
    s32 j;
    s32 k;
    self = FALSE;
    nk = 0;
    nm = 0;
    ret = TRUE;
    for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
        DWCMatchSynNode *e = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByIndex(i);
        if (e != NULL) {
            if ((1 << e->attemptUserData[2]) & mask) {
                keep[nm] = e->aidAndPrivate; nm++;
            } else {
                kick[nk] = e->aidAndPrivate; nk++;
            }
        }
    }
    if (((BOOL (*)(void))DWCi_IsNewNodeInfoValid)()) {
        DWCMatchSynNode *me = (DWCMatchSynNode *)(DWCi_GetMatchCnt() + 0x554);
        if (mask & (1 << me->attemptUserData[2])) {
            keep[nm] = me->aidAndPrivate; nm++;
        } else {
            kick[nk] = me->aidAndPrivate; nk++;
            self = TRUE;
        }
    }
    for (j = 0; j < nm; j++) {
        u32 id = keep[j];
        DWCMatchSynNode *e = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByProfileId(id);
        if (((BOOL (*)(void))DWCi_IsNewNodeInfoValid)() && e == NULL && id == F32_DWCi_CloseClientsExcept(0x554)) {
            e = (DWCMatchSynNode *)(DWCi_GetMatchCnt() + 0x554);
        }
        if (e != NULL) {
            DWCi_SendMatchCommand(0x10, id, e->profileId, (*(u16 *)&e->localIp), kick, nk);
            if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
                ret = FALSE;
            }
        }
    }
    F8_DWCi_CloseClientsExcept(0x629) = 1;
    if (self) {
        DWCi_CloseConnectionHardByAid(F8_DWCi_CloseClientsExcept(0x56a));
        DWCi_ClearNewNodeInfo();
    }
    for (nm = 0; nm < nk; nm++) {
        s32 r = ((s32 (*)(u32, u32))DWCi_GetAidFromProfileId)(kick[nm], 0);
        if (r != 0xff) {
            DWCi_CloseConnectionHardByAid(r);
        }
    }
    F8_DWCi_CloseClientsExcept(0x629) = 0;
    return ret;
}

void DWCi_SendMatchSynPacket(s32 a, u8 b) {
    u32 buf[2];
    u32 size = 4;
    u32 *p = buf;
    DWCNodeInfo *e;
    s32 n;
    u8 i;
    s32 j;
    u64 t;

    switch (b) {
    case 2:
        if (((BOOL (*)(void))DWCi_IsNewNodeInfoValid)() && a == F8(0x56a)) {
            *p = 1;
            break;
        }
        size = 0x1c;
        p = ((void * (*)(u32, u32))DWC_Alloc)(4, 0x1c);
        if (p == NULL) {
            return;
        }
        p[0] = 0;
        e = (DWCNodeInfo *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x554);
        p[1] = ((e->hasPrivateAddress << 16) & 0xffff0000) | e->aid;
        p[2] = e->profileId;
        p[3] = e->publicIp;
        p[4] = e->localIp;
        p[5] = ((e->publicPort << 16) & 0xffff0000) | e->localPort;
        p[6] = (*(u32 *)&e->attemptUserData);
        break;
    case 3:
        ((u8 *)p)[0] = *(u16 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x630);
        ((u8 *)p)[1] = *(u16 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x630) >> 8;
        break;
    case 4:
        if (((BOOL (*)(void))DWCi_IsNewNodeInfoValid)() && a == F8(0x56a)) {
            if (DWCi_IsFullmeshTopology()) {
                n = 0;
            } else {
                n = DWCi_NodeInfoList_GetCount() - 1;
            }
            if (n == 0) {
                ((u8 *)p)[0] = 0;
                ((u8 *)p)[1] = 0;
                ((u8 *)p)[2] = 0;
                ((u8 *)p)[3] = 0;
                p[1] = F32(0x7c8);
                size = 8;
                break;
            }
            size = n * 0x18;
            size += 8;
            p = ((void * (*)(u32, u32))DWC_Alloc)(4, size);
            if (p == NULL) {
                return;
            }
            p[0] = n;
            j = 1;
            for (i = 0; i < n; i++) {
                e = (DWCNodeInfo *)DWCi_NodeInfoList_GetByIndex(i + 1);
                p[(u32)j++] = ((e->hasPrivateAddress << 16) & 0xffff0000) | e->aid;
                p[(u32)j++] = e->profileId;
                p[(u32)j++] = e->publicIp;
                p[(u32)j++] = e->localIp;
                p[(u32)j++] = ((e->publicPort << 16) & 0xffff0000) | e->localPort;
                p[(u32)j++] = (*(u32 *)&e->attemptUserData);
            }
            p[(u32)j] = F32(0x7c8);
        } else {
            size = 8;
            ((u8 *)p)[0] = 0;
            ((u8 *)p)[1] = 0;
            ((u8 *)p)[2] = 0;
            ((u8 *)p)[3] = 0;
            p[1] = F32(0x7c8);
        }
        break;
    }
    ((void (*)(s32, s32, void *, u32))DWCi_SendReliable)(b, a, p, size);
    if (p != buf) {
        ((void (*)(u32, void *, u32))DWC_Free)(4, p, 0);
    }
    t = OS_GetTick();
    *(u64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x658) = t;
}

static inline DWCMatchSynNode *Self(void) {
    return (DWCMatchSynNode *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x554);
}

BOOL DWCi_ProcessMatchSynTimeout(void) {
    u64 elapsed;
    u64 now;
    s32 i;
    u8 id;

    if (F32(0x61c) == 8 || F32(0x61c) == 0x13 || F32(0x61c) == 0x17 || F32(0x61c) == 0x14) {
        now = OS_GetTick();
        elapsed = ((now - F64(0x658)) * 64) / 0x82ea;
    } else {
        return TRUE;
    }
    switch ((s32)F32(0x61c)) {
    case 8:
        if (F64(0x670) < elapsed) {
            DWCi_NodeInfoList_GetCount();
            F32(0x57c) = 0;
            if (((BOOL (*)(u32))DWCi_CancelPreConnectedClientProcess)(*((u32 * (*)(void))DWCi_NodeInfoList_GetHost)()) == 0) {
                return FALSE;
            }
        }
        break;
    case 0x13:
        if (6000 < elapsed) {
            F8(0x62c)++;
            if (F8(0x62c) > 5) {
                F8(0x62c) = 0;
                now = OS_GetTick();
                F64(0x658) = now;
                DWCi_DropUnsyncedClients();
            } else {
                for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
                    id = ((DWCMatchSynNode * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i)->attemptUserData[2];
                    if (!(F32(0x650) & (1 << id))) {
                        DWCi_SendMatchSynPacket(id, 2);
                    }
                }
                id = Self()->attemptUserData[2];
                if (!(F32(0x650) & (1 << id))) {
                    DWCi_SendMatchSynPacket(id, 2);
                }
            }
        }
        break;
    case 0x17:
        if (3000 < elapsed) {
            DWCi_SendMatchSynAckToAll();
        }
        break;
    case 0x14:
        if (F16(0x630) < elapsed) {
            DWCi_PostProcessConnection(3);
        }
        break;
    }
    return TRUE;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

BOOL DWCi_DropUnsyncedClients(void) {
    if (!DWCi_CloseClientsExcept(((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->synAckBitmap)) {
        return FALSE;
    }
    if (DWCi_NodeInfoList_GetCount() > 1 || ((BOOL (*)(void))DWCi_IsNewNodeInfoValid)()) {
        u64 t = OS_GetTick();
        ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->synTick = t;
        DWCi_SetMatchStatus(0x17);
    } else if (!((BOOL (*)(void *))DWCi_CancelPreConnectedServerProcess)((void *)((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->newClientProfileId)) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_SendMatchSynAckToAll(void) {
    s32 i;
    if (DWCi_GetHostState() == 2) {
        for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
            DWCi_SendMatchSynPacket(((DWCMatchSynNode * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i)->attemptUserData[2], 4);
        }
        if (((BOOL (*)(void))DWCi_IsNewNodeInfoValid)()) {
            DWCi_SendMatchSynPacket(((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->peer.aid, 4);
        }
        DWCi_SetMatchStatus(0x14);
    }
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

BOOL DWCi_SendCancelMatchSynCommand(u32 id, s32 type) {
    void *tmp;
    s32 flag;
    DWCMatchSynNode *p;
    u64 t;
    if (type == 0xd) {
        tmp = (void *)((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->newClientProfileId;
        flag = 1;
    } else {
        flag = 0;
    }
    p = (DWCMatchSynNode *)DWCi_NodeInfoList_GetByProfileId(id);
    if (p == NULL) {
        return FALSE;
    }
    DWCi_SendMatchCommand(type, id, p->profileId, (*(u16 *)&p->localIp), &tmp, flag);
    if (((BOOL (*)(void))DWCi_HandleMatchCommandError)()) {
        return FALSE;
    }
    t = OS_GetTick();
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->cancelTick = t;
    return TRUE;
}

BOOL DWCi_ProcessCancelMatchSynCommand(u32 a, s32 b, u32 c) {
    u64 now;
    u64 v;
    u32 k;
    s32 i;

    if (DWC_GetState() != 5) {
        return TRUE;
    }
    switch (b) {
    case 0xd:
        if (F32(0x61c) != 7) {
            DWCi_SetMatchStatus(7);
            F32(0x680) = c;
            if (F32(0x57c) != 0) {
                F32(0x57c) = 0;
            }
            DWCi_ClearNewNodeInfo();
        }
        if (!DWCi_SendCancelMatchSynCommand(a, 0xe)) {
            return FALSE;
        }
        break;
    case 0xe:
        if (F32(0x61c) == 0x11) {
            now = OS_GetTick();
            if (((now - F64(0x660)) * 64 / 0x82ea) / 2 > 300) {
                v = ((now - F64(0x660)) * 64 / 0x82ea) / 2 - 300;
                if (F16(0x632) < v) {
                    F16(0x632) = v;
                }
            }
            k = ((u32 (*)(u32, u32))DWCi_GetAidFromProfileId)(a, 0);
            if (k != 0xff) {
                F32(0x654) |= 1 << k;
            }
            if (DWCi_GetClientAidBitmap(1) == F32(0x654)) {
                for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
                    if (!DWCi_SendCancelMatchSynCommand(((DWCMatchSynNode * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i)->aidAndPrivate, 0xf)) {
                        return FALSE;
                    }
                }
                DWCi_SetMatchStatus(0x12);
            }
        } else {
            if (!DWCi_SendCancelMatchSynCommand(a, 0xf)) {
                return FALSE;
            }
        }
        break;
    case 0xf:
        if (F32(0x61c) == 7) {
            DWCi_RestartFromCancel(2);
        }
        break;
    }
    return TRUE;
}

BOOL DWCi_ProcessCancelMatchSynTimeout(void) {
    u64 ms;
    s32 i;
    if (F32(0x61c) == 7 || F32(0x61c) == 0x11 || F32(0x61c) == 0x12) {
        u64 now = OS_GetTick();
        ms = _ll_udiv((now - *(u64 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x660)) << 6, 0x82ea);
    } else {
        return TRUE;
    }
    switch (F32(0x61c)) {
    case 7:
        if (ms > 6000) {
            if (!DWCi_SendCancelMatchSynCommand(((DWCMatchSynNode * (*)(s32))DWCi_NodeInfoList_GetByIndex)(0)->aidAndPrivate, 0xe)) {
                return FALSE;
            }
        }
        break;
    case 0x11:
        if (ms > 6000) {
            F8(0x62d)++;
            if (F8(0x62d) > 5) {
                if (!DWCi_CloseClientsExcept(F32(0x654))) {
                    return FALSE;
                }
                if (DWCi_NodeInfoList_GetCount() > 1) {
                    u64 v;
                    u8 *p;
                    F8(0x62d) = 0;
                    v = OS_GetTick();
                    p = ((u8 * (*)(void))DWCi_GetMatchCnt)();
                    *(u32 *)(p + 0x660) = (u32)v;
                    *(u32 *)(p + 0x664) = (u32)(v >> 32);
                } else {
                    DWCi_RestartFromCancel(2);
                }
            } else {
                for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
                    DWCMatchSynNode *e = ((DWCMatchSynNode * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i);
                    if (!(F32(0x654) & (1 << e->attemptUserData[2]))) {
                        if (!DWCi_SendCancelMatchSynCommand(e->aidAndPrivate, 0xd)) {
                            return FALSE;
                        }
                    }
                }
            }
        }
        break;
    case 0x12:
        if (ms > *(u16 *)(((u8 * (*)(void))DWCi_GetMatchCnt)() + 0x632)) {
            DWCi_RestartFromCancel(2);
        }
        break;
    }
    return TRUE;
}

u8 DWCi_GetNewMatchKeyID(void) {
    u8 i;
    for (i = 0; i < 0x9a; i++) {
        if (sGameMatchKeys_dwc_match[i].unk0 == 0) {
            return (u8)(i + 100);
        }
    }
    return 0;
}

void DWCi_ClearGameMatchKeys(void) {
    s32 i;
    for (i = 0; i < 0x9a; i++) {
        if (sGameMatchKeys_dwc_match[i].unk4 != 0) {
            ((void (*)(s32, u32, s32))DWC_Free)(4, sGameMatchKeys_dwc_match[i].unk4, 0);
        }
    }
    MIi_CpuClear32(0, sGameMatchKeys_dwc_match, sizeof(sGameMatchKeys_dwc_match));
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

BOOL DWCi_IsProfileIdInMatchFriends(s32 v) {
    s32 i;
    s32 r;
    if (((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->friendList == 0) {
        return FALSE;
    }
    for (i = 0; i < ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->friendIndexCount; i++) {
        r = DWCi_GetProfileIDFromList(((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->friendIndexList[(u32)i]);
        if (r > 0 && r == v) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 DWCi_CheckServerKeys(void *p) {
    if (SBServerGetIntValue(p, data_0210ed44, -1) == -1) {
        return 0;
    }
    if (SBServerGetIntValue(p, data_0210ed50, -1) == -1) {
        return 0;
    }
    if (SBServerGetIntValue(p, data_0210ed10, -1) == -1) {
        return 0;
    }
    if (SBServerGetIntValue(p, data_0210ed04, -1) == -1) {
        return 0;
    }
    return SBServerGetIntValue(p, data_0210ec44, 0);
}

s32 DWCi_GetAidFromProfileId(void) {
    s32 t0 = ((s32 (*)())DWCi_NodeInfoList_GetByProfileId)();
    if (t0 == 0) {
        return 0xff;
    }
    return *(u8 *)((u8 *)t0 + 0x16);
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

u32 DWCi_GetClientAidBitmap(BOOL self) {
    u32 m = 0;
    s32 i;
    for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
        m |= 1 << ((DWCMatchSynNode * (*)(s32))DWCi_NodeInfoList_GetByIndex)(i)->attemptUserData[2];
    }
    if (!self) {
        m |= 1 << ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->peer.aid;
    }
    return m;
}

#pragma thumb reset

/* object returned by DWCi_GetMatchCnt */

#pragma thumb on

void DWCi_ResetPolling(void) {
    u64 t;
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->pollCount = 0;
    t = OS_GetTick();
    ((DWCMatchControl * (*)(void))DWCi_GetMatchCnt)()->pollTick = t;
}

s32 DWCi_HandleGPError_dwc_match(s32 res) {
    s32 code;
    s32 err;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        code = 9;
        err = -1;
        break;
    case 2:
        code = 9;
        err = -2;
        break;
    case 3:
        code = 6;
        err = -10;
        break;
    case 4:
        code = 6;
        err = -20;
        break;
    }
    DWCi_StopMatchingWithError(code, err - 81000);
    return res;
}

s32 DWCi_HandleSBError(s32 res) {
    s32 code;
    s32 err;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        code = 6;
        err = -50;
        break;
    case 2:
        code = 6;
        err = -30;
        break;
    case 3:
        code = 6;
        err = -20;
        break;
    case 4:
        code = 6;
        err = -40;
        break;
    case 5:
        code = 9;
        err = -1;
        break;
    case 6:
        code = 9;
        err = -2;
        break;
    }
    DWCi_StopMatchingWithError(code, err - 85000);
    return res;
}

s32 DWCi_HandleQR2Error(s32 res) {
    s32 code;
    s32 err;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        code = 6;
        err = -50;
        break;
    case 2:
        code = 6;
        err = -60;
        break;
    case 3:
        code = 6;
        err = -30;
        break;
    case 4:
        code = 6;
        err = -80;
        break;
    case 5:
        code = 6;
        err = -20;
        break;
    }
    switch (DWC_GetState()) {
    case 2:
        DWCi_StopLogin(code, err - 64000);
        break;
    case 4:
        DWCi_StopMatchingWithError(code, err - 84000);
        break;
    default:
        DWCi_SetError(code, err - 94000);
        break;
    }
    return res;
}

s32 DWCi_HandleNNError(s32 res) {
    s32 code;
    s32 err;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        code = 9;
        err = -1;
        break;
    case 2:
        code = 6;
        err = -50;
        break;
    case 3:
        code = 6;
        err = -30;
        break;
    }
    DWCi_StopMatchingWithError(code, err - 86000);
    return res;
}

#pragma opt_propagation off

s32 DWCi_HandleNNResult(s32 res) {
    s32 code;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    default:
        code = 6;
        break;
    }
    if (code != 0) {
        DWCi_StopMatchingWithError(code, -0x14ff9);
    }
    return res;
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

s32 DWCi_HandleGT2Error_dwc_match(s32 res) {
    s32 code;
    s32 err;
    if (res == 0) {
        return 0;
    }
    switch (res) {
    case 1:
        code = 9;
        err = -1;
        break;
    case 2:
    case 5:
        code = 0;
        err = 0;
        res = 0;
        break;
    case 3:
        code = 6;
        err = -10;
        break;
    case 4:
        code = 6;
        err = -30;
        break;
    case 6:
        code = 6;
        err = -70;
        break;
    case 7:
        code = 6;
        err = -80;
        break;
    }
    if (code != 0) {
        DWCi_StopMatchingWithError(code, err - 87000);
    }
    return res;
}

#pragma thumb reset

