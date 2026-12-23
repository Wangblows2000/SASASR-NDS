#include <nitro/types.h>

typedef struct {
    void *vt;
    u8 pad4[0x24];
    s32 f28;
    u8 pad2c[4];
    u32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    u16 f54;
    u8 f56;
    u8 f57;
    u8 f58;
    u8 f59;
    u8 f5a;
    u8 f5b;
    u8 f5c;
} UnkStruct_02058d10;

typedef struct {
    u8 pad0[8];
    s32 f8;
} UnkStruct_0210961c;

extern u8 iSAL1_ChannelData_vtable[];
extern UnkStruct_0210961c sChannelDataStatics;
void iSAL1_Item_ctorName(UnkStruct_02058d10 *o);

#pragma thumb on
UnkStruct_02058d10 *iSAL1_ChannelData_ctorName(UnkStruct_02058d10 *o) {
    iSAL1_Item_ctorName(o);
    o->vt = iSAL1_ChannelData_vtable;
    o->f30 = 0x0ac44000;
    o->f58 = 0;
    o->f56 = 0x10;
    o->f5a = 0;
    o->f54 = 1;
    o->f5b = 3;
    o->f5c = 0;
    o->f57 = 0;
    o->f34 = 0;
    o->f38 = 0;
    o->f4c = 0;
    o->f50 = 0;
    o->f3c = 0;
    o->f40 = 0;
    o->f44 = 0;
    o->f59 = 0;
    o->f48 = 0;
    o->f28 = sChannelDataStatics.f8;
    return o;
}
#pragma thumb reset
