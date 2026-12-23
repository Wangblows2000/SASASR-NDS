#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

typedef struct {
    u8 pad0[2];
    u16 code;
    u16 type;
} UnkMsg_020482cc;

void WirelessHostLink_OnPortReceive(void);
void NetLink_CallMpStartCallback(UnkStruct_wlhost *p, UnkMsg_020482cc *m);
void WfsShare_StartParent(u32 a);
u32 WM_GetAID(void);
void NetSession_Join(u32 h, u8 aid);
void WM_SetPortCallback(s32 a, void (*cb)(void), s32 b);
void NetSession_SendUpdate(u32 h, UnkStruct_wlhost *p);

void WirelessHostLink_OnMpEvent(UnkMsg_020482cc *m) {
    UnkStruct_wlhost *p = gWirelessHostLink;
    LatchHostError(p, m->code);
    switch (m->type) {
    case 0xa:
        NetLink_CallMpStartCallback(p, m);
        if (p->f3190) {
            WfsShare_StartParent(p->f3190);
        }
        NetSession_Join(p->h, WM_GetAID());
        WM_SetPortCallback(0xc, WirelessHostLink_OnPortReceive, 0);
        WM_SetPortCallback(4, WirelessHostLink_OnPortReceive, 0);
        if (p->f31b8 == 0) {
            NetSession_SendUpdate(p->h, p);
        }
        break;
    case 0xb:
    case 0xc:
    case 0xd:
        break;
    }
}

#pragma thumb reset
