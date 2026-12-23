#include <nitro/types.h>

#pragma thumb on

extern u8 WirelessClientLink_vtable[];
extern u32 gWirelessClientLink;
void NetHeap_Free(u32, u32);
void NetPacketHeap_dtor(void *);
void NetLink_dtorBase(void *);
void _ZdlPv(void *);

typedef struct {
    void *vtbl;
    u8 pad4[4];
    u32 unk8;
    u8 padc[0x3194 - 0xc];
    u8 unk3194[0x31ac - 0x3194];
    u32 unk31ac;
    u32 unk31b0;
    u32 unk31b4;
    u32 unk31b8;
    u8 pad31bc[0x3efc - 0x31bc];
    u32 unk3efc;
} UnkStruct_020454f4;

UnkStruct_020454f4 *WirelessClientLink_deletingDtor(UnkStruct_020454f4 *o) {
    o->vtbl = WirelessClientLink_vtable;
    NetHeap_Free(o->unk8, o->unk3efc);
    NetHeap_Free(o->unk8, o->unk31b8);
    NetHeap_Free(o->unk8, o->unk31b4);
    NetHeap_Free(o->unk8, o->unk31b0);
    NetHeap_Free(o->unk8, o->unk31ac);
    gWirelessClientLink = 0;
    NetPacketHeap_dtor(o->unk3194);
    NetLink_dtorBase(o);
    _ZdlPv(o);
    return o;
}

#pragma thumb reset
