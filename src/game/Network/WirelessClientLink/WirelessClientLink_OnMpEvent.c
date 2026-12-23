#include <nitro/types.h>
#include <w55/wlerr.h>

#pragma thumb on

typedef struct {
    u8 pad0[2];
    u16 code;
    u16 type;
} UnkMsg_02046b08;

void WirelessClientLink_OnPortReceive(void);
void NetLink_CallMpStartCallback(UnkStruct_wlchild *p, UnkMsg_02046b08 *m);
void WfsShare_StartChild(u32 a);
void NetSession_Join(u32 h, u8 aid);
void NetSession_AddPlayer(u32 h, u8 aid);
void WM_SetPortCallback(s32 a, void (*cb)(void), s32 b);
void NetSession_SendUpdate(u32 h, UnkStruct_wlchild *p);

void WirelessClientLink_OnMpEvent(UnkMsg_02046b08 *m) {
    UnkStruct_wlchild *p = gWirelessClientLink;
    LatchError(p, m->code);
    switch (m->type) {
    case 0xa:
        NetLink_CallMpStartCallback(p, m);
        if (p->f3190) {
            WfsShare_StartChild(p->f3190);
        }
        NetSession_Join(p->h, p->f3f04);
        NetSession_AddPlayer(p->h, 0);
        WM_SetPortCallback(0xc, WirelessClientLink_OnPortReceive, 0);
        WM_SetPortCallback(4, WirelessClientLink_OnPortReceive, 0);
        if (p->f3f08 == 0) {
            NetSession_SendUpdate(p->h, p);
        }
        p->f10 = 4;
        break;
    case 0xb:
    case 0xc:
    case 0xd:
        break;
    }
}

#pragma thumb reset
