#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

extern u32 WirelessHostLink_vtable;
void NetLink_ctor(UnkStruct_wlhost *p, s32 kind, u32 a, u32 b, u32 c);
void NetPacketHeap_ctor(void *p, u32 a, u32 size);
u32 NetHeap_AllocAligned(u32 heap, u32 size, u32 align, u32 tag);

UnkStruct_wlhost *WirelessHostLink_ctor(UnkStruct_wlhost *p, u32 a, u32 b, u32 c) {
    NetLink_ctor(p, 1, a, b, c);
    NetPacketHeap_ctor(p->sub, a, 0x2000);
    p->vt = (u32)&WirelessHostLink_vtable;
    gWirelessHostLink = p;
    p->f31a8 = 0;
    p->f31d0 = 0;
    p->f31d1 = 0;
    p->f31d2 = 0;
    p->f31d3 = 1;
    p->f31d4 = 0;
    p->f31d5 = 0;
    p->f31d6 = 0;
    p->f31b8 = 0;
    p->f31bc = NetHeap_AllocAligned(p->f8, 0x400, 0x20, 0x4f);
    p->f31c0 = NetHeap_AllocAligned(p->f8, 0x400, 0x20, 0x50);
    p->f31c4 = NetHeap_AllocAligned(p->f8, 0xf00, 0x20, 0x51);
    p->f31c8 = NetHeap_AllocAligned(p->f8, 0x70, 0x20, 0x52);
    p->f31cc = NetHeap_AllocAligned(p->f8, 0x40, 0x20, 0x53);
    p->f31dc = 0;
    p->f31d7 = 1;
    p->f31d8 = 0;
    return p;
}

#pragma thumb reset
