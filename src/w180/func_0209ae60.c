#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0209ae60 {
    s32 count;
    u32 unk4;
    s32 stride;
    u32 unkC;
    u32 unk10;
    u8 *data;
} UnkStruct_0209ae60;

void *func_0209ae60(UnkStruct_0209ae60 *p, s32 i) {
    if (i < 0 || i >= p->count) {
        return NULL;
    }
    return p->data + p->stride * i;
}

#pragma thumb reset
