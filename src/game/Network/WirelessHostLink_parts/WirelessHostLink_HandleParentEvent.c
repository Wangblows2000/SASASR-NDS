// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/WirelessHostLink.h"
#include "game/Network/MultibootParent.h"
#include "game/Network/NetEventQueue.h"
#include "game/Network/NetHeap.h"
#include "game/Network/NetSession.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_standard.h"
#include "libs/NitroSDK/wm/wm_sync.h"

typedef struct UnkMsg_020480c0 UnkMsg_020480c0;

struct UnkMsg_020480c0 {
    u32 lo : 8;
    u32 mid : 8;
    u32 size : 16;
    u16 f4;
};

/* w55: kind-1 wireless object (ctor WirelessHostLink_ctor), singleton gWirelessHostLink. */
extern "C" {

static inline void LatchHostError(UnkStruct_wlhost *p, u32 code) {
    if (p->f31a8 == 0) {
        switch (code) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            NetEventQueue_PushSimple((u8 *)p->fc, 0xf);
            p->f31a8 = code;
            break;
        }
    }
}

}

struct HostV_020480c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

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
        ((void (*)(void (*)(), u32, u16, u32, u16, u32))WM_StartMP)(((void (*)(void))WirelessHostLink_OnMpEvent), p->f31bc, a, p->f31c0, b, 1);
        break;
    }
    case 2:
        break;
    case 7:
        if (p->f31dc != 0 && MultibootParent_HasChildWithMacAddress((MultibootParent *)p->f31dc, ev->fa) == 0) {
            WM_Disconnect((void *)send, ev->f10);
        } else {
            p->f31d0 = 1;
            send = TRUE;
            ((void (*)(u32, u8))NetSession_AddPlayer)(p->h, ev->f10);
        }
        break;
    case 9:
        p->f31d0 = 1;
        ((void (*)(u32, u8))NetSession_RemovePlayer)(p->h, ev->f10);
        if (NetSession_GetRemotePlayerMask((u8 *)p->h) == 0 && p->f31d7 != 0) {
            ((HostV_020480c0 *)p)->v4();
        }
        send = TRUE;
        break;
    case 0x1a:
        p->f31d0 = 1;
        send = TRUE;
        ((void (*)(u32, u8))NetSession_RemovePlayer)(p->h, ev->f10);
        break;
    }
    if (send) {
        u16 x = NetSession_GetPlayerMask(p->h);
        u16 n = NetSession_GetRemotePlayerMask((u8 *)p->h);
        if (n != 0) {
            UnkMsg_020480c0 *m = (UnkMsg_020480c0 *)NetPacketHeap_Alloc(p->sub, 8);
            u32 r;
            m->size = 8;
            m->lo = 0x39;
            m->f4 = x;
            r = WM_SetMPDataToPortEx((void *)((void (*)(void))WirelessHostLink_OnDataSent), 0, (u16 *)m, 8, n, 12, 1);
            if (r != 2) {
                NetPacketHeap_Free(p->sub, (s32)m);
                LatchHostError(p, r);
            }
        }
    }
}

#pragma thumb reset
