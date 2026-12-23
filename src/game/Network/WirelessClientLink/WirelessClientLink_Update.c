#include <nitro/types.h>

#pragma thumb on

void LoadingScreen_CheckLid(void);
u32 NetLink_GetState(void *);
void NetSession_SendUpdate(u32, void *);

typedef struct {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[0x3f08 - 8];
    u32 unk3f08;
    u8 pad3f0c[0x3f14 - 0x3f0c];
    u8 unk3f14;
} UnkStruct_02045c5c;

void WirelessClientLink_Update(UnkStruct_02045c5c *o) {
    if (o->unk3f14 == 0) {
        LoadingScreen_CheckLid();
        if (NetLink_GetState(o) == 4 && o->unk3f08 == 0 && *(volatile u32 *)((u8 *)o + 0x3f08) == 0) {
            NetSession_SendUpdate(o->unk4, o);
        }
    }
}

#pragma thumb reset
