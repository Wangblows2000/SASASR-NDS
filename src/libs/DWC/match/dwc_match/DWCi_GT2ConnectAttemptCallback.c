#include <nitro/types.h>

typedef struct {
    u8 idx;
    u8 b1;
    u8 pad2[2];
    u32 unk4;
} UnkRec93_02093b40;

extern char data_0210ebec[];
extern char data_0210ebf8[];
extern char data_0210ec04[];

u8 *DWCi_GetMatchCnt(void);
void gt2Reject(u32 sock, const char *msg, s32 n);
s32 strtoul(const char *s, char **end, s32 base);
s32 DWCi_GetFreeConnectionIndex(void);
s32 DWCi_StopMeshMaking(void);
void DWCi_ClearSentCommand(void);
void DWCi_SetMatchStatus(u32 v);
void DWCi_StopMatchingWithError(s32 err, s32 code);
BOOL gt2Accept(u32 sock, u32 v);
s32 DWCi_NodeInfoList_GetCount(void);
u32 *DWCi_GetConnectionEntry(s32 idx);
UnkRec93_02093b40 *DWCi_GetConnectionRecord(s32 idx);
void DWCi_ResetLastRecvTick(u8 v);
void gt2SetConnectionData(u32 sock, UnkRec93_02093b40 *rec);
void DWCi_PostProcessConnection(u32 v);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define U16(o) (*(u16 *)(DWCi_GetMatchCnt() + (o)))
#define U8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))
#define SWAP16(s) (u16)((((s) >> 8) & 0xff) | (((s) << 8) & 0xff00))

#pragma thumb on
void DWCi_GT2ConnectAttemptCallback(u32 a0, u32 sock, u32 ip, u16 port, s32 a4, const char *s5, u32 a6)
{
    s32 idx;
    s32 n = 0;
    s32 m;
    u32 *pp;
    UnkRec93_02093b40 *rec;

    if (DWCi_GetMatchCnt() != 0 && F32(0x61c) == 5) {
        return;
    }
    if (DWCi_GetMatchCnt() == 0 || F32(0x61c) != 6 || U8(0x62a) != 0) {
        gt2Reject(sock, data_0210ebec, -1);
        return;
    }
    if (s5 != 0 && a6 != 0) {
        n = strtoul(s5, 0, 10);
    }
    idx = DWCi_GetFreeConnectionIndex();
    if (idx == -1) {
        gt2Reject(sock, data_0210ebf8, -1);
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
            gt2Reject(sock, data_0210ec04, -1);
            return;
        }
    }
    *(u64 *)(DWCi_GetMatchCnt() + 0x608) = 0;
    if (gt2Accept(sock, F32(0x8)) == 0) {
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
    pp = DWCi_GetConnectionEntry(idx);
    rec = DWCi_GetConnectionRecord(idx);
    *pp = sock;
    rec->idx = idx;
    rec->b1 = U8(0x56a);
    rec->unk4 = F32(0x554);
    DWCi_ResetLastRecvTick(rec->b1);
    gt2SetConnectionData(sock, rec);
    DWCi_PostProcessConnection(2);
}
#pragma thumb reset
