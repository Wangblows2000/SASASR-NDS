#include <nitro/types.h>

typedef struct {
    u16 f0;
    u8 pad2[0x14];
} UnkEnt_0204a6e4;

typedef struct {
    u8 pad0[0x78c];
    u8 f78c;
    u8 f78d;
} UnkStruct_0204a6e4;

extern void *data_027e018c;
s32 NetManager_GetLinkType(void *);
u8 *NetManager_GetHostLink(void *);
UnkEnt_0204a6e4 *WirelessHostLink_GetGameInfo(void *);
void WirelessHostLink_RequestUpdateGameInfo(void *);
void *NetManager_GetSession(void *);
BOOL NetSession_IsPlayerActive(void *, u32);
u16 *NetSession_GetPlayerName(void *, u32);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

#pragma thumb on
void FrontEnd_UpdateHostGameInfo(UnkStruct_0204a6e4 *o) {
    BOOL changed;
    UnkEnt_0204a6e4 *tab;
    u32 i;
    if (NetManager_GetLinkType(data_027e018c) != 1) {
        return;
    }
    changed = FALSE;
    if (NetManager_GetHostLink(data_027e018c) == 0) {
        return;
    }
    tab = WirelessHostLink_GetGameInfo(NetManager_GetHostLink(data_027e018c));
    for (i = 0; i < 4; i++) {
        if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), i) == 0) {
            if (tab[i].f0 != 0) {
                tab[i].f0 = 0;
                changed = TRUE;
            }
        } else if (tab[i].f0 == 0) {
            u16 *src = NetSession_GetPlayerName(NetManager_GetSession(data_027e018c), i);
            if (*src != 0) {
                MI_CpuCopy8(src, &tab[i], 0x16);
                changed = TRUE;
            }
        }
    }
    if (o->f78c) {
        *(u16 *)((u8 *)tab + 0x5a) = 4;
        changed = TRUE;
        o->f78c = 0;
    }
    if (changed) {
        o->f78d = 1;
    }
    if (o->f78d) {
        BOOL idle = NetManager_GetHostLink(data_027e018c)[0x31d1] == 0;
        if (idle) {
            WirelessHostLink_RequestUpdateGameInfo(NetManager_GetHostLink(data_027e018c));
            o->f78d = 0;
        }
    }
}
#pragma thumb reset
