#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[2];
    u16 unk2;
    u32 unk4;
} UnkAddr_02098b0c;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[6];
    u32 unk8;
} UnkReq_02098b0c;

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
} UnkEnt_02098b0c;

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_StopMeshMaking(void);
void DWCi_SetMatchStatus(u32);
BOOL DWCi_CancelPreConnectedServerProcess(u32);
BOOL DWCi_CancelPreConnectedClientProcess(u32);
void DWCi_GetGT2ConnectMessage(char *, s32);
char *gt2AddressToString(u32, u16, char *);
s32 gt2Connect(u32, void *, char *, char *, s32, s32, u32, s32);
void DWCi_HandleGT2Error_dwc_match(s32);
UnkEnt_02098b0c *DWCi_NodeInfoList_GetByProfileId(u32);
s32 DWCi_HandleNNResult(s32);
BOOL DWCi_ProcessNNFailure(u32);
void DWCi_DoNatNegotiationAsync(UnkReq_02098b0c *);
BOOL DWCi_HandleNNError(void);
u64 OS_GetTick(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F16(o) (*(u16 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))
#define F64(o) (*(u64 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_NNCompletedCallback(s32 a, u32 b, UnkAddr_02098b0c *addr, UnkReq_02098b0c *req) {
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
        req->unk8 = 0;
        if (req->unk0 != 0) {
            F32(0x564) = addr->unk4;
            port = addr->unk2;
            F16(0x568) = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
            F8(0x5f8) = 0;
            F32(0x5fc) = 0;
            F64(0x600) = 0;
            DWCi_SetMatchStatus(F32(0x61c) == 0xe ? 0xf : 6);
            F8(0xc) = 0;
            DWCi_GetGT2ConnectMessage(buf, 0x18);
            w = DWCi_GetMatchCnt();
            url = gt2AddressToString(F32(0x564), F16(0x568), NULL);
            ret = gt2Connect(**(u32 **)(w + 4), NULL, url, buf, -1, 0x1388, F32(8), 0);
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
            if (DWCi_CancelPreConnectedServerProcess(F32(0x554))) {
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
    if (req->unk8 == 0) {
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
    if (req->unk0 == 0) {
        if (ret == 1 || ret == 3 || (ret == 2 && req->unk1 >= 1)) {
            req->unk8 = 0;
            if (DWCi_ProcessNNFailure(0)) {
                if (DWCi_CancelPreConnectedClientProcess(F32(0x554))) {
                    return;
                }
            }
            return;
        }
        req->unk1++;
        DWCi_DoNatNegotiationAsync(req);
        if (DWCi_HandleNNError()) {
            return;
        }
        return;
    }
    now = OS_GetTick();
    F64(0x600) = now;
    if (ret == 1 || ret == 3 || (ret == 2 && F8(0x5f8) >= 1)) {
        req->unk8 = 0;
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
        if (DWCi_CancelPreConnectedServerProcess(F32(0x554))) {
            return;
        }
    }
end:;
}

#pragma thumb reset
