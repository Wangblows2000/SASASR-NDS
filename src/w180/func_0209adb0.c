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

void *func_0209ae60(UnkStruct_0209ae60 *p, s32 i);

void func_0209adb0(UnkStruct_0209ae60 *p, s32 i) {
    if (p->cb != NULL) {
        void *e = func_0209ae60(p, i);
        p->cb(e);
    }
}

#pragma thumb reset
