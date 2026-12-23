#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0209ae60 {
    s32 count;
    u32 unk4;
    s32 stride;
    u32 unkC;
    void (*cb)(void *);
    u8 *data;
} UnkStruct_0209ae60;

void *ArrayNth(UnkStruct_0209ae60 *p, s32 i);

void FreeElement_darray(UnkStruct_0209ae60 *p, s32 i) {
    if (p->cb != NULL) {
        void *e = ArrayNth(p, i);
        p->cb(e);
    }
}

#pragma thumb reset
