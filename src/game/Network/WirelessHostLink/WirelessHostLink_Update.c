#include <w12/wl.h>

#pragma thumb on

typedef struct {
    UnkStruct_wl b;
    u8 pad[0x3190 - sizeof(UnkStruct_wl)];
    u32 unk3190;
    u8 pad3194[0x31b8 - 0x3194];
    u32 unk31b8;
    u8 pad31bc[0x31d4 - 0x31bc];
    u8 unk31d4;
    u8 pad31d5[3];
    u8 unk31d8;
    u8 unk31d9;
} UnkStruct_02047694;

u32 NetLink_GetState(void *);
BOOL WfsShare_GetBusyBitmap(u32);
void NetSession_SendUpdate(UnkStruct_wlsub *, void *);
BOOL NetSession_IsJoined(UnkStruct_wlsub *);
void WirelessHostLink_OnMpFrequencySet(void);
u32 WM_SetMPFrequency(void (*)(void), u8);
void NetLink_WaitCallback(void *, u32);

void WirelessHostLink_Update(UnkStruct_02047694 *o) {
    if (o->unk31d4 == 0) {
        if (NetLink_GetState(o) == 5 && o->unk31b8 == 0 && (o->unk3190 == 0 || !WfsShare_GetBusyBitmap(o->unk3190)) &&
            *(volatile u32 *)((u8 *)o + 0x31b8) == 0) {
            NetSession_SendUpdate(o->b.h, o);
        }
        if (NetSession_IsJoined(o->b.h) && o->unk31d8 != 0) {
            o->unk31d8 = 0;
            if (WM_SetMPFrequency(WirelessHostLink_OnMpFrequencySet, o->unk31d9) == 2) {
                NetLink_WaitCallback(o, 1);
            }
        }
    }
}

#pragma thumb reset
