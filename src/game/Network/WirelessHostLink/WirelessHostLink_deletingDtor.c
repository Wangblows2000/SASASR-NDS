#include <nitro/types.h>

#pragma thumb on

extern u8 WirelessHostLink_vtable[];
extern u32 gWirelessHostLink;
void NetHeap_Free(u32, u32);
void NetPacketHeap_dtor(void *);
void NetLink_dtorBase(void *);
void _ZdlPv(void *);

typedef struct {
    void *vtbl;
    u8 pad4[4];
    u32 unk8;
    u8 padc[0x3194 - 0xc];
    u8 unk3194[0x31bc - 0x3194];
    u32 unk31bc;
    u32 unk31c0;
    u32 unk31c4;
    u32 unk31c8;
    u32 unk31cc;
} UnkStruct_020470d0;

UnkStruct_020470d0 *WirelessHostLink_deletingDtor(UnkStruct_020470d0 *o) {
    o->vtbl = WirelessHostLink_vtable;
    NetHeap_Free(o->unk8, o->unk31cc);
    NetHeap_Free(o->unk8, o->unk31c8);
    NetHeap_Free(o->unk8, o->unk31c4);
    NetHeap_Free(o->unk8, o->unk31c0);
    NetHeap_Free(o->unk8, o->unk31bc);
    gWirelessHostLink = 0;
    NetPacketHeap_dtor(o->unk3194);
    NetLink_dtorBase(o);
    _ZdlPv(o);
    return o;
}

#pragma thumb reset
