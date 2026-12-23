#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; void *f8; } UnkEnt_0204a4f4;
typedef struct {
    u8 pad[0x91c];
    s32 f91c;
    UnkEnt_0204a4f4 ents[4];
} UnkStruct_0204a4f4;
extern void *data_027e018c;
void *NetManager_GetClientLink(void *);
s32 NetLink_GetState(void *);
void MI_CpuFill8(void *, s32, u32);
void WirelessClientLink_RequestConnect(void *, s32);
void FrontEnd_ConnectToHost(UnkStruct_0204a4f4 *o, s32 x) {
    void *n;
    u32 i;
    n = NetManager_GetClientLink(data_027e018c);
    if (n != NULL && NetLink_GetState(n) == 2) {
        o->f91c = 1;
        for (i = 0; i < 4; i++) {
            o->ents[i].f4 = 0;
            MI_CpuFill8(o->ents[i].f8, 0, 4);
        }
        WirelessClientLink_RequestConnect(NetManager_GetClientLink(data_027e018c), x);
    }
}
#pragma thumb reset
