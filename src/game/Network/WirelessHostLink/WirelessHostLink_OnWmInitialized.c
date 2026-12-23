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
} UnkStruct_wlmsg;

extern UnkStruct_wlmain *gWirelessHostLink;
void NetEventQueue_PushSimple(u32, u32);
void NetLink_SignalCallbackDone(UnkStruct_wlmain *);
void WirelessHostLink_OnIndication(void);
void WM_SetIndCallback(void (*)(void));

void WirelessHostLink_OnWmInitialized(UnkStruct_wlmsg *msg) {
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
    NetLink_SignalCallbackDone(g);
    WM_SetIndCallback(WirelessHostLink_OnIndication);
}

#pragma thumb reset
