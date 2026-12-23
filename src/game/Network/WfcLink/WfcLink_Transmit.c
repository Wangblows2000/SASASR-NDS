#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

typedef struct {
    u32 pad : 12;
    u32 mask : 4;
    u32 size : 16;
} UnkMsg_02044e4c;

u32 DWC_SendUnreliableBitmap(u32 mask, const UnkMsg_02044e4c *m, u32 size);
BOOL WfcLink_PollError(UnkStruct_wlobj *p);
void WfcLink_HandleError(UnkStruct_wlobj *p);
BOOL DWC_IsSendableReliable(u8 aid);
UnkStruct_wlpeer *NetPacketHeap_Alloc(void *heap, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

BOOL WfcLink_Transmit(UnkStruct_wlobj *p, const UnkMsg_02044e4c *m, s32 flag) {
    u8 ret;
    ret = TRUE;
    if (flag == 0) {
        p->f3358 = ret;
        if (m->mask != DWC_SendUnreliableBitmap(m->mask, m, m->size)) {
            if (WfcLink_PollError(p)) {
                WfcLink_HandleError(p);
            }
            ret = FALSE;
        }
        p->f3358 = 0;
    } else {
        u32 i;
        u32 mask;
        for (i = 0; i < 4; i++) {
            if ((m->mask & (1 << i)) && p->f3360[i] == 0) {
                DWC_IsSendableReliable(i);
            }
        }
        mask = m->mask;
        if (mask) {
            UnkStruct_wlpeer *q = NetPacketHeap_Alloc(p->sub, m->size + 0x14);
            q->f10 = mask;
            q->f12 = 0;
            MI_CpuCopy8(m, &q->f14, m->size);
            for (i = 0; i < 4; i++) {
                q->next[i] = 0;
                if (mask & (1 << i)) {
                    if (p->f3360[i] == 0) {
                        p->f3360[i] = q;
                    } else {
                        UnkStruct_wlpeer *e = p->f3360[i];
                        while (e->next[i]) {
                            e = e->next[i];
                        }
                        e->next[i] = q;
                    }
                }
            }
        }
    }
    return ret;
}

#pragma thumb reset
