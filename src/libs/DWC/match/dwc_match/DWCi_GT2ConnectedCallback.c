#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    u32 unk4;
} UnkStruct_02091ad0;

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_StopMeshMaking(void);
void DWCi_SetMatchStatus(u32);
void DWCi_ClearStoppedMeshInfo(void);
BOOL DWCi_CancelPreConnectedServerProcess(u32);
void DWCi_GetGT2ConnectMessage(char *, s32);
char *gt2AddressToString(u32, u16, char *);
s32 gt2Connect(u32, void *, char *, char *, s32, s32, u32, s32);
void DWCi_HandleGT2Error_dwc_match(s32);
s32 DWCi_GetFreeConnectionIndex(void);
void DWCi_StopMatchingWithError(s32, s32);
u32 *DWCi_GetConnectionEntry(s32);
UnkStruct_02091ad0 *DWCi_GetConnectionRecord(s32);
void DWCi_ResetLastRecvTick(u8);
void gt2SetConnectionData(u32, UnkStruct_02091ad0 *);
void DWCi_PostProcessConnection(u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F16(o) (*(u16 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_GT2ConnectedCallback(u32 a0, s32 a1) {
    char buf[0x18];
    if ((DWCi_GetMatchCnt() == NULL || (F32(0x61c) != 6 && F32(0x61c) != 0xf)) && F32(0x5a8) != 0xf) {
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
                    DWCi_CancelPreConnectedServerProcess(F32(0x554));
                    return;
                }
                DWCi_GetGT2ConnectMessage(buf, 0x18);
                w = DWCi_GetMatchCnt();
                url = gt2AddressToString(F32(0x564), F16(0x568), NULL);
                ret = gt2Connect(**(u32 **)(w + 4), NULL, url, buf, -1, 0x1388, F32(8), 0);
                if (ret == 1) {
                    DWCi_HandleGT2Error_dwc_match(ret);
                    return;
                }
                if (ret != 0) {
                    if (DWCi_CancelPreConnectedServerProcess(F32(0x554))) {
                        return;
                    }
                }
            } else {
                if (DWCi_CancelPreConnectedServerProcess(F32(0x554))) {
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
            p = DWCi_GetConnectionEntry(id);
            e = DWCi_GetConnectionRecord(id);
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
            gt2SetConnectionData(a0, e);
            if (F32(0x61c) == 0xf || F32(0x5a8) == 0xf) {
                DWCi_PostProcessConnection(0);
            } else {
                DWCi_PostProcessConnection(1);
            }
        }
    }
}

#pragma thumb reset
