#include <nitro/types.h>
#include "engine/Audio/iSAL1_Item.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/AudioUtil.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"

typedef struct UnkQuad_02058fa8 UnkQuad_02058fa8;
typedef struct UnkSave_02058fa8 UnkSave_02058fa8;

struct UnkQuad_02058fa8 {
    u8 b[4];
};

struct UnkSave_02058fa8 {
    u8 name[0x20];
    UnkQuad_02058fa8 f20;
    UnkQuad_02058fa8 f24;
};

#pragma thumb on

void iSAL1_Item_dtorBase(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
}

s32 iSAL1_Item_SetName(u8 *p0, s32 p1) {
    if ((s32)p1 == 0) {
        *(u8 *)((u8 *)p0 + 0x4) = 0;
        *(u32 *)((u8 *)p0 + 0x24) = 0;
    } else {
        s32 t0 = ((s32 (*)())Audio_HashString)(p1);
        *(u32 *)((u8 *)p0 + 0x24) = t0;
        strlen((const char *)p1);
        ((s32 (*)())AudioUtil_StrNCpy)(((u8 *)p0 + 0x4), p1, 0x1f);
    }
    return 0;
}

s32 iSAL1_Item_SetId(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x24) = p1;
    return 0;
}

s32 iSAL1_Item_GetId(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x24);
}

s32 iSAL1_Item_GetName(s32 p0) {
    return (s32)((u8 *)p0 + 0x4);
}

s32 iSAL1_Item_GetTypeId(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x28);
}

s32 iSAL1_Item_Update(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x2c) = (*(u32 *)((u8 *)p0 + 0x2c) + (s32)p1);
    return 0;
}

s32 iSAL1_Item_Serialise(iSAL1_Item *o, void **out, s32 *size) {
    UnkSave_02058fa8 *buf = ((void * (*)(s32, s32, s32))Audio_Alloc)(1, 0x28, 0);
    if (buf == NULL) {
        *out = NULL;
        *size = 0;
        return 1;
    }
    memcpy(buf, ((u8 *)&o->name), 0x20);
    {
        u8 *d = buf->f20.b;
        u8 *src = (*(UnkQuad_02058fa8 *)&o->id).b;
        d[0] = src[0]; d[1] = src[1]; d[2] = src[2]; d[3] = src[3];
    }
    {
        u8 *d = buf->f24.b;
        u8 *src = (*(UnkQuad_02058fa8 *)&o->typeId).b;
        d[0] = src[0]; d[1] = src[1]; d[2] = src[2]; d[3] = src[3];
    }

    *out = buf;
    *size = 0x28;
    return 0;
}
#pragma thumb reset

