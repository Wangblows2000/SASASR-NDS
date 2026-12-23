#include <nitro/types.h>
#include <w55/wlerr.h>

#pragma thumb on

typedef struct {
    u32 pad : 12;
    u32 mask : 4;
    u32 size : 16;
} UnkMsg_02046e48;

void WirelessClientLink_OnDataSent(void);
void *NetPacketHeap_Alloc(void *heap, u32 size);
void NetPacketHeap_Free(void *heap, void *ptr);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
u32 WM_SetMPDataToPortEx(void (*cb)(void), s32 a, void *buf, u16 size, u16 mask, u16 port, u16 flag);

BOOL WirelessClientLink_Transmit(UnkStruct_wlchild *p, UnkMsg_02046e48 *m, u32 flag) {
    void *buf = NetPacketHeap_Alloc(p->sub, m->size);
    u32 r;
    MI_CpuCopy8(m, buf, m->size);
    if (!flag) {
        u32 en = OS_DisableInterrupts();
        p->f3f08++;
        OS_RestoreInterrupts(en);
    }
    {
        u16 mask = m->mask;
        u16 size = m->size;
        r = WM_SetMPDataToPortEx(WirelessClientLink_OnDataSent, 0, buf, size, mask, flag ? 0xc : 4, flag);
    }
    if (r != 2) {
        NetPacketHeap_Free(p->sub, buf);
        LatchError(p, r);
        {
            u32 en = OS_DisableInterrupts();
            p->f3f08--;
            OS_RestoreInterrupts(en);
        }
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
