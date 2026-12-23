#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    s32 state;
    s32 next;
    s32 fc;
    s32 f10;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
    s32 f18;
} Ctx_020405dc;

extern void *data_027e018c;
extern s32 sWfsLoggedWaitState;
extern s32 sWfsLoggedLinkState;

s32 NetManager_GetLinkState(void *p);
s32 WFS_GetStatus(void);
void *NetManager_GetClientLink(void *p);
void NetManager_GetHostLink(void *p);
BOOL WirelessClientLink_GetFirstHost(void *p, u32 *a, void *b, u32 *c, u8 *d, u8 *e);
void WirelessClientLink_RequestConnect(void *p, s32 v);
void WfsShare_StateCallback(u32 x);
void *WfsShare_Allocate(u32 a, u32 b, u32 c);
void WFS_InitChild(u32 d, void (*cb)(u32), void *(*alloc)(u32, u32, u32), void *arg);
void WFS_InitParent(u32 d, void (*cb)(u32), void *(*alloc)(u32, u32, u32), void *arg, u32 e, u32 f, u32 g);
void WirelessHostLink_RequestStartParent(void);
void WFS_EnableSync(u32 x);
s32 WFS_GetPacketSize(void);
void WFS_GetCurrentBitmap(void);
void WFS_GetSyncBitmap(void);
void WFS_SetPacketSize(s32 x);

void WfsShare_Update(Ctx_020405dc *p)
{
    switch (p->state) {
    case 0:
        break;
    case 1:
        if (p->b16 != 0) {
            p->state = 4;
            p->next = 0;
        } else {
            p->state = 4;
            p->next = 5;
        }
        break;
    case 2: {
        s32 v = p->fc;
        if (v == NetManager_GetLinkState(data_027e018c)) {
            p->state = p->next;
            p->next = 0;
            break;
        }
        if (sWfsLoggedWaitState == v) {
            NetManager_GetLinkState(data_027e018c);
        }
        sWfsLoggedWaitState = p->fc;
        sWfsLoggedLinkState = NetManager_GetLinkState(data_027e018c);
        break;
    }
    case 3:
        if (p->f10 == WFS_GetStatus()) {
            p->state = p->next;
            p->next = 0;
        }
        break;
    case 4:
        if (p->b16 == 0 && NetManager_GetLinkState(data_027e018c) == 2) {
            u8 b[0x70];
            u32 c;
            u32 a;
            u8 d[2];
            if (WirelessClientLink_GetFirstHost(NetManager_GetClientLink(data_027e018c), &a, b, &c, &d[0], &d[1])) {
                WirelessClientLink_RequestConnect(NetManager_GetClientLink(data_027e018c), c);
                WFS_InitChild(5, WfsShare_StateCallback, WfsShare_Allocate, p);
                p->state = 3;
                p->next = 5;
                p->f10 = 2;
            }
        }
        if (p->b16 != 0 && p->b14 != 0) {
            NetManager_GetHostLink(data_027e018c);
            WirelessHostLink_RequestStartParent();
            p->f18 = 0x100;
            WFS_InitParent(5, WfsShare_StateCallback, WfsShare_Allocate, p, 0x100, 0, 1);
            WFS_EnableSync(0);
            p->state = 5;
            p->next = 0;
        }
        break;
    case 5:
        if (p->b16 != 0) {
            s32 v;
            WFS_GetPacketSize();
            WFS_GetCurrentBitmap();
            WFS_GetSyncBitmap();
            v = p->f18;
            if (v != WFS_GetPacketSize()) {
                WFS_SetPacketSize(v);
            }
        }
        break;
    case 6:
        if (NetManager_GetLinkState(data_027e018c) == 4) {
            p->state = p->next;
            p->next = 0;
        }
        break;
    }
}

#pragma thumb reset
