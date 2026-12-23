#include <nitro/types.h>
#include "engine/Audio/iSAL1_ChannelData.h"
#include "engine/Audio/iSAL1_Item.h"

typedef struct UnkStruct_0210961c UnkStruct_0210961c;

struct UnkStruct_0210961c {
    u8 pad0[8];
    s32 f8;
};

#pragma thumb on
iSAL1_ChannelData *iSAL1_ChannelData_ctorName(iSAL1_ChannelData *o, s32 name) {
    ((void (*)(iSAL1_ChannelData *, s32))iSAL1_Item_ctorName)(o, name);
    o->base.vtable = (void **)iSAL1_ChannelData_vtable;
    o->sampleRate = 0x0ac44000;
    o->unk_58 = 0;
    o->bitsPerSample = 0x10;
    o->encoding = 0;
    o->channelCount = 1;
    o->unk_5b = 3;
    o->sourceType = 0;
    o->isStreaming = 0;
    o->data = 0;
    o->dataSize = 0;
    o->unk_4c = 0;
    o->path = 0;
    o->offset = 0;
    o->unk_40 = 0;
    o->unk_44 = 0;
    o->fileFormat = 0;
    o->platformData = 0;
    o->base.typeId = (*(UnkStruct_0210961c *)sChannelDataStatics).f8;
    return o;
}

iSAL1_ChannelData *iSAL1_ChannelData_ctorId(iSAL1_ChannelData *o, s32 id) {
    ((void (*)(iSAL1_ChannelData *, s32))iSAL1_Item_ctorId)(o, id);
    o->base.vtable = (void **)iSAL1_ChannelData_vtable;
    o->sampleRate = 0x0ac44000;
    o->unk_58 = 0;
    o->bitsPerSample = 0x10;
    o->encoding = 0;
    o->channelCount = 1;
    o->unk_5b = 3;
    o->sourceType = 0;
    o->isStreaming = 0;
    o->data = 0;
    o->dataSize = 0;
    o->unk_4c = 0;
    o->path = 0;
    o->offset = 0;
    o->unk_40 = 0;
    o->unk_44 = 0;
    o->fileFormat = 0;
    o->platformData = 0;
    o->base.typeId = (*(UnkStruct_0210961c *)sChannelDataStatics).f8;
    return o;
}

s32 _ZdlPv();

s32 iSAL1_ChannelData_deletingDtor(s32 p0) {
    ((s32 (*)())iSAL1_Item_dtorBase)(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

s32 iSAL1_ChannelData_dtor(s32 p0) {
    ((s32 (*)())iSAL1_Item_dtorBase)(p0);
    return (s32)p0;
}

#pragma thumb reset

