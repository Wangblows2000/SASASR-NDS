#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

typedef struct {
    u8 pad0[2];
    u16 code;
    u8 pad4[4];
    u16 f8;
    u16 fa;
} UnkMsg_02047778;

u32 WM_GetAllowedChannel(void);
void WM_MeasureChannel(void (*cb)(UnkMsg_02047778 *m), s32 a, s32 b, u16 ch, s32 c);
void NetLink_SignalCallbackDone(UnkStruct_wlhost *p);

void WirelessHostLink_OnChannelMeasured(UnkMsg_02047778 *m) {
    UnkStruct_wlhost *p = gWirelessHostLink;
    u32 mask;
    s32 n;
    LatchHostError(p, m->code);
    if (m->fa < p->f31b4) {
        p->f31b0 = m->f8;
        p->f31b4 = m->fa;
    }
    mask = WM_GetAllowedChannel();
    while (p->f31ac < 16 && !((1 << p->f31ac) & mask)) {
        p->f31ac++;
    }
    n = ++p->f31ac;
    if (n < 16) {
        WM_MeasureChannel(WirelessHostLink_OnChannelMeasured, 3, 0x11, n, 0x1e);
    } else {
        NetLink_SignalCallbackDone(p);
    }
}

#pragma thumb reset
