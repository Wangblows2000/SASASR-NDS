#include <nitro/types.h>
#include "game/Network/WfsShare.h"
#include "engine/Resource/UiFile.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetHeap.h"
#include "game/Network/NetManager.h"
#include "game/Network/WirelessClientLink.h"
#include "game/Network/WirelessHostLink.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/wfs/wfs.h"

#pragma thumb on

void WfsShare_StateCallback(void) {
    WFS_GetStatus();
}

s32 WfsShare_Allocate(void **p, void *b, void *c) {
    if (p == NULL) {
        OS_Terminate();
    }
    if (c == NULL) {
        return NetHeap_Alloc(*p, (s32)b, 0x46);
    }
    NetHeap_Free(*p, (s32)c);
    return 0;
}

void WfsShare_OnParentLinkReady(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x14) = 1;
}

void WfsShare_OnChildLinkReady(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x14) = 1;
}

void WfsShare_StartParent(u8 *p0) {
    WFS_Start();
    *(u8 *)((u8 *)p0 + 0x15) = 1;
}

void WfsShare_StartChild(u8 *p0) {
    WFS_Start();
    *(u8 *)((u8 *)p0 + 0x15) = 1;
}

s32 WfsShare_ctor(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0x14) = 0;
    *(u8 *)((u8 *)p0 + 0x15) = 0;
    *(u8 *)((u8 *)p0 + 0x16) = 0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u8 *)gWfsPacketReceived = 0;
    return (s32)p0;
}

void WfsShare_GetCurrentBitmap(void) {
    WFS_GetCurrentBitmap();
}

void WfsShare_GetBusyBitmap(void) {
    WFS_GetBusyBitmap();
}

s32 WfsShare_HasReceivedPacket(void) {
    return *(u8 *)gWfsPacketReceived;
}

void WfsShare_Begin(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        ((s32 (*)())OS_Terminate)(t0);
    }
    *(u8 *)((u8 *)p0 + 0x16) = p1;
    *(u32 *)((u8 *)p0 + 0x4) = 1;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    if ((s32)p1 == 0) {
        ((s32 (*)())UiFile_SetUseLargeReadBuffer)(1, 0);
    }
}

void WfsShare_End(u8 *p0) {
    WFS_End();
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u8 *)((u8 *)p0 + 0x15) = 0;
    *(u8 *)((u8 *)p0 + 0x14) = 0;
}

void WfsShare_Update(WfsShare *p)
{
    switch (p->state) {
    case 0:
        break;
    case 1:
        if (p->isParent != 0) {
            p->state = 4;
            p->nextState = 0;
        } else {
            p->state = 4;
            p->nextState = 5;
        }
        break;
    case 2: {
        s32 v = p->waitLinkState;
        if (v == NetManager_GetLinkState((*(void * *)data_027e018c))) {
            p->state = p->nextState;
            p->nextState = 0;
            break;
        }
        if (sWfsLoggedWaitState == v) {
            NetManager_GetLinkState((*(void * *)data_027e018c));
        }
        sWfsLoggedWaitState = p->waitLinkState;
        sWfsLoggedLinkState = NetManager_GetLinkState((*(void * *)data_027e018c));
        break;
    }
    case 3:
        if (p->waitWfsState == WFS_GetStatus()) {
            p->state = p->nextState;
            p->nextState = 0;
        }
        break;
    case 4:
        if (p->isParent == 0 && NetManager_GetLinkState((*(void * *)data_027e018c)) == 2) {
            u8 b[0x70];
            u32 c;
            u32 a;
            u8 d[2];
            if (WirelessClientLink_GetFirstHost((WirelessClientLink *)NetManager_GetClientLink((*(void * *)data_027e018c)), &a, b, &c, &d[0], &d[1])) {
                WirelessClientLink_RequestConnect(NetManager_GetClientLink((*(void * *)data_027e018c)), c);
                WFS_InitChild(5, ((void (*)(u32))WfsShare_StateCallback), ((void * (*)(u32, u32, u32))WfsShare_Allocate), (u32)p);
                p->state = 3;
                p->nextState = 5;
                p->waitWfsState = 2;
            }
        }
        if (p->isParent != 0 && p->isLinkReady != 0) {
            NetManager_GetHostLink((*(void * *)data_027e018c));
            ((void (*)(void))WirelessHostLink_RequestStartParent)();
            p->packetSize = 0x100;
            WFS_InitParent(5, ((void (*)(u32))WfsShare_StateCallback), ((void * (*)(u32, u32, u32))WfsShare_Allocate), (u32)p, 0x100, 0, 1);
            WFS_EnableSync(0);
            p->state = 5;
            p->nextState = 0;
        }
        break;
    case 5:
        if (p->isParent != 0) {
            s32 v;
            WFS_GetPacketSize();
            WFS_GetCurrentBitmap();
            WFS_GetSyncBitmap();
            v = p->packetSize;
            if (v != WFS_GetPacketSize()) {
                WFS_SetPacketSize(v);
            }
        }
        break;
    case 6:
        if (NetManager_GetLinkState((*(void * *)data_027e018c)) == 4) {
            p->state = p->nextState;
            p->nextState = 0;
        }
        break;
    }
}

#pragma thumb reset

