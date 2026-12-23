#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

typedef struct {
    u32 pad : 12;
    u32 mask : 4;
    u32 size : 16;
} UnkMsg_020483ac;

typedef struct {
    u8 pad0[2];
    u16 err;
    u16 type;
    u16 port;
    u8 pad8[4];
    UnkMsg_020483ac *data;
    u16 size;
    u16 aid;
} UnkEvent_020483ac;

void WirelessHostLink_OnDataSent(void);
void DC_InvalidateRange(void *p, u32 n);
void *NetPacketHeap_Alloc(void *heap, u32 size);
void NetPacketHeap_Free(void *heap, void *ptr);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
u32 WM_SetMPDataToPortEx(void (*cb)(void), s32 a, void *buf, u16 size, u16 mask, u16 port, u16 flag);
void NetSession_ReceivePacket(u32 h, UnkMsg_020483ac *m, u32 size);

void WirelessHostLink_HandlePortReceive(UnkStruct_wlhost *p, UnkEvent_020483ac *ev) {
    if (ev->err == 0 && ev->type == 0x15) {
        UnkMsg_020483ac *m;
        DC_InvalidateRange(ev->data, ev->size);
        m = ev->data;
        if (m->mask != 1) {
            u16 dst = m->mask & ~1 & ~(1 << ev->aid);
            if (dst) {
                void *buf = NetPacketHeap_Alloc(p->sub, ev->size);
                u32 r;
                MI_CpuCopy8(ev->data, buf, ev->size);
                if (ev->port == 4) {
                    u32 en = OS_DisableInterrupts();
                    p->f31b8++;
                    OS_RestoreInterrupts(en);
                }
                r = WM_SetMPDataToPortEx(WirelessHostLink_OnDataSent, 0, buf, ev->size, dst, ev->port, 0);
                if (r != 2) {
                    NetPacketHeap_Free(p->sub, buf);
                    LatchHostError(p, r);
                    if (ev->port == 4) {
                        u32 en = OS_DisableInterrupts();
                        p->f31b8--;
                        OS_RestoreInterrupts(en);
                    }
                }
            }
        }
        if (m->mask & 1) {
            NetSession_ReceivePacket(p->h, ev->data, ev->size);
        }
    }
}

#pragma thumb reset
