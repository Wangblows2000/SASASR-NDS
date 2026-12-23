#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

extern u8 data_0210eee8[];
void *DWCi_GetGT2ConnectionByAid(u8 aid);
BOOL DWC_IsServerMyself(void);
W33Ent *DWCi_NodeInfoList_GetByIndex(s32 idx);
void *DWC_Alloc(s32 heap, u32 size);
void DWC_Free(s32 heap, void *p, u32 size);
void strncpy(void *dst, const void *src, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
s32 gt2Send(void *p, const void *buf, s32 size, s32 flag);

void DWCi_SendUnreliable(u8 type, u8 aid, const void *buf, s32 size, s32 mode) {
    s32 relay = 0;
    void *p = DWCi_GetGT2ConnectionByAid(aid);
    u8 *pkt;
    if (p == NULL) {
        if (DWC_IsServerMyself()) {
            return;
        }
        p = DWCi_GetGT2ConnectionByAid(DWCi_NodeInfoList_GetByIndex(0)->unk16);
        if (p == NULL) {
            return;
        }
        relay = 1;
    }
    if (mode == 1 && relay == 1) {
        pkt = DWC_Alloc(4, size + 8);
        if (pkt == NULL) {
            return;
        }
        strncpy(pkt, data_0210eee8, 3);
        pkt[3] = type;
        *(u32 *)(pkt + 4) = 1 << aid;
        MI_CpuCopy8(buf, pkt + 8, size);
        gt2Send(p, pkt, size + 8, 0);
        if (pkt != NULL) {
            DWC_Free(4, pkt, 0);
        }
        return;
    }
    gt2Send(p, buf, size, 0);
}

#pragma thumb reset
