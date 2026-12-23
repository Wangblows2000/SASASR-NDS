#include <nitro/types.h>
#include <w55/wlchild.h>

#pragma thumb on


extern u32 WirelessClientLink_vtable;
extern u32 gDebugMenu;
extern u8 sNetSendDelay;
extern u8 data_021082a0;
extern u8 data_021082b0;
void NetLink_ctor(UnkStruct_wlchild *p, s32 kind, u32 a, u32 b, u32 c);
void NetPacketHeap_ctor(void *p, u32 a, u32 size);
void DebugMenu_AddInt(u32 a, void *b, void *c, void *d, s32 e, s32 f);
void MIi_CpuClearFast(u32 val, void *dst, u32 n);
u32 NetHeap_AllocAligned(u32 heap, u32 size, u32 align, u32 tag);

UnkStruct_wlchild *WirelessClientLink_ctor(UnkStruct_wlchild *p, u32 a, u32 b, u32 c) {
    u32 i;
    NetLink_ctor(p, 2, a, b, c);
    NetPacketHeap_ctor(p->sub, a, 0x2000);
    p->vt = (u32)&WirelessClientLink_vtable;
    gWirelessClientLink = p;
    DebugMenu_AddInt(gDebugMenu, &sNetSendDelay, &data_021082a0, &data_021082b0, 1, 0);
    p->f31a8 = 0;
    p->f322c = 0;
    p->f3f08 = 0;
    p->f3f12 = 0;
    p->f3f13 = 0;
    p->f3f14 = 0;
    p->f3f15 = 0;
    p->f3f18 = 0;
    p->f3f19 = 0;
    p->f3f16 = 0;
    p->f3f0c = 1;
    MIi_CpuClearFast(0, p->buf, 0xc80);
    for (i = 0; i < 16; i++) {
        p->ptrs[i] = &p->buf[i];
    }
    p->f3ef0 = 0;
    p->f322c = 1;
    p->f31ac = NetHeap_AllocAligned(p->f8, 0xf00, 0x20, 0x4a);
    p->f31b0 = NetHeap_AllocAligned(p->f8, 0x400, 0x20, 0x4b);
    p->f31b4 = NetHeap_AllocAligned(p->f8, 0x400, 0x20, 0x4c);
    p->f31b8 = NetHeap_AllocAligned(p->f8, 0x400, 0x20, 0x4d);
    p->f3efc = NetHeap_AllocAligned(p->f8, 0xc0, 0x20, 0x4e);
    p->f3f00 = *(vu32 *)0x02fffc3c;
    return p;
}

#pragma thumb reset
