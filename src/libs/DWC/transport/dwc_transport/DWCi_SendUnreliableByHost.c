#include <nitro/types.h>
#include <w33/trans.h>
#include <w33/dwc33.h>

#pragma thumb on

extern u8 data_0210eee8[];
BOOL DWCi_IsError(void);
BOOL DWC_IsServerMyself(void);
void *DWCi_GetGT2ConnectionByAid(u8 aid);
u8 DWC_GetMyAID(void);
W33Ent *DWCi_NodeInfoList_GetByIndex(s32 idx);
void *DWC_Alloc(s32 heap, u32 size);
void DWC_Free(s32 heap, void *p, u32 size);
void strncpy(void *dst, const void *src, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
s32 gt2Send(void *p, const void *buf, s32 size, s32 flag);

BOOL DWCi_SendUnreliableByHost(u32 mask, const void *buf, s32 size) {
    void *p = NULL;
    W33Ent *ent;
    u8 *pkt;
    u8 i;
    if (DWCi_IsError()) {
        return (BOOL)p;
    }
    if (DWC_IsServerMyself() == 1) {
        return (BOOL)p;
    }
    if (size > sTransWork_dwc_transport->maxSize - 8) {
        return (BOOL)p;
    }
    ent = DWCi_NodeInfoList_GetByIndex(0);
    if (ent != NULL) {
        p = DWCi_GetGT2ConnectionByAid(ent->unk16);
    }
    if (ent == NULL || p == NULL) {
        return FALSE;
    }
    pkt = DWC_Alloc(4, size + 8);
    if (pkt == NULL) {
        return FALSE;
    }
    strncpy(pkt, data_0210eee8, 3);
    pkt[3] = DWC_GetMyAID();
    *(u32 *)(pkt + 4) = mask;
    MI_CpuCopy8(buf, pkt + 8, size);
    gt2Send(p, pkt, size + 8, 0);
    if (pkt != NULL) {
        DWC_Free(4, pkt, 0);
    }
    if (sTransWork_dwc_transport->sendCb != NULL) {
        for (i = 0; i < 32; i++) {
            if ((1 << i) & mask) {
                sTransWork_dwc_transport->sendCb(size, i, sTransWork_dwc_transport->sendArg);
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
