#include <w12/wl.h>

#pragma thumb on

typedef struct {
    UnkStruct_wl b;
    u8 pad[0x31a8 - sizeof(UnkStruct_wl)];
    u32 unk31a8;
} UnkStruct_wlmain;

void NetErrorScreen_Show(u32);
void NetEventQueue_PushSimple(u32, u32);

static inline BOOL check_mode2(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void WirelessClientLink_ForceError(UnkStruct_wlmain *g) {
    if (g->unk31a8 == 0) {
        if (check_mode2()) {
            NetErrorScreen_Show(0);
        }
        NetEventQueue_PushSimple(g->b.unkc, 0xf);
        g->unk31a8 = 1;
    }
}

#pragma thumb reset
