// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w55/wlhost.h>

struct HostV_020480c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

typedef struct {
    u8 pad0[2];
    u16 err;
    u8 pad4[4];
    u16 type;
    u8 fa[6];
    u16 f10;
} UnkEvent_020480c0;

typedef struct {
    u32 lo : 8;
    u32 mid : 8;
    u32 size : 16;
    u16 f4;
} UnkMsg_020480c0;

extern "C" {

s32 WM_GetMPReceiveBufferSize(void);
s32 WM_GetMPSendBufferSize(void);
void OS_Terminate(void);
void WM_StartMP(void (*cb)(void), u32 a, u16 an, u32 b, u16 bn, u32 c);
s32 MultibootParent_HasChildWithMacAddress(u32 h, u8 *mac);
void WM_Disconnect(u32 a, u16 aid);
void NetSession_AddPlayer(u32 h, u8 aid);
void NetSession_RemovePlayer(u32 h, u8 aid);
u32 NetSession_GetRemotePlayerMask(u32 h);
u32 NetSession_GetPlayerMask(u32 h);
void *NetPacketHeap_Alloc(void *heap, u32 size);
void NetPacketHeap_Free(void *heap, void *ptr);
u32 WM_SetMPDataToPortEx(void (*cb)(void), s32 a, void *buf, u16 size, u16 mask, u16 port, u16 flag);
void WirelessHostLink_OnMpEvent(void);
void WirelessHostLink_OnDataSent(void);
void WirelessHostLink_HandleParentEvent(UnkStruct_wlhost *p, UnkEvent_020480c0 *ev);

}

#pragma thumb on

void WirelessHostLink_HandleParentEvent(UnkStruct_wlhost *p, UnkEvent_020480c0 *ev) {
    u32 err = ev->err;
    BOOL send;

    if (err == 0 && ev->type == 2) {
        return;
    }
    LatchHostError(p, err);
    send = FALSE;
    switch (ev->type) {
    case 0: {
        s32 a;
        s32 b;
        p->f31d0 = 1;
        p->f31d2 = 1;
        a = WM_GetMPReceiveBufferSize();
        b = WM_GetMPSendBufferSize();
        if (a >= 0x400) {
            OS_Terminate();
        }
        if (b >= 0x400) {
            OS_Terminate();
        }
        WM_StartMP(WirelessHostLink_OnMpEvent, p->f31bc, a, p->f31c0, b, 1);
        break;
    }
    case 2:
        break;
    case 7:
        if (p->f31dc != 0 && MultibootParent_HasChildWithMacAddress(p->f31dc, ev->fa) == 0) {
            WM_Disconnect(send, ev->f10);
        } else {
            p->f31d0 = 1;
            send = TRUE;
            NetSession_AddPlayer(p->h, ev->f10);
        }
        break;
    case 9:
        p->f31d0 = 1;
        NetSession_RemovePlayer(p->h, ev->f10);
        if (NetSession_GetRemotePlayerMask(p->h) == 0 && p->f31d7 != 0) {
            ((HostV_020480c0 *)p)->v4();
        }
        send = TRUE;
        break;
    case 0x1a:
        p->f31d0 = 1;
        send = TRUE;
        NetSession_RemovePlayer(p->h, ev->f10);
        break;
    }
    if (send) {
        u16 x = NetSession_GetPlayerMask(p->h);
        u16 n = NetSession_GetRemotePlayerMask(p->h);
        if (n != 0) {
            UnkMsg_020480c0 *m = (UnkMsg_020480c0 *)NetPacketHeap_Alloc(p->sub, 8);
            u32 r;
            m->size = 8;
            m->lo = 0x39;
            m->f4 = x;
            r = WM_SetMPDataToPortEx(WirelessHostLink_OnDataSent, 0, m, 8, n, 12, 1);
            if (r != 2) {
                NetPacketHeap_Free(p->sub, m);
                LatchHostError(p, r);
            }
        }
    }
}

#pragma thumb reset
