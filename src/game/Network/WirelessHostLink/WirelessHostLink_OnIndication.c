#include <w12/wl.h>

#pragma thumb on

typedef struct {
    UnkStruct_wl b;
    u8 pad[0x31a8 - sizeof(UnkStruct_wl)];
    u32 unk31a8;
} UnkStruct_wlmain;

typedef struct {
    u16 unk0;
    u16 code;
    u16 sub;
} UnkStruct_wlmsg;

extern UnkStruct_wlmain *gWirelessHostLink;
void NetEventQueue_PushSimple(u32, u32);
void NetLink_SignalCallbackDone(UnkStruct_wlmain *);

void WirelessHostLink_OnIndication(UnkStruct_wlmsg *msg) {
    UnkStruct_wlmain *g = gWirelessHostLink;
    u16 code = msg->code;
    if (g->unk31a8 == 0) {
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
            NetEventQueue_PushSimple(g->b.unkc, 0xf);
            g->unk31a8 = code;
            break;
        }
    }
    switch (msg->sub) {
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x17:
        break;
    case 0x16:
        if (g->unk31a8 == 0) {
            NetEventQueue_PushSimple(g->b.unkc, 0xf);
            g->unk31a8 = 8;
        }
        break;
    }
}

#pragma thumb reset
