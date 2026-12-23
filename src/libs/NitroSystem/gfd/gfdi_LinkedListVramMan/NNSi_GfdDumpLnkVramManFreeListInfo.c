#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020c0b30 {
    u32 a;
    u32 b;
    u32 f8;
    struct UnkStruct_020c0b30 *next;
} UnkStruct_020c0b30;

void NNSi_GfdDumpLnkVramManFreeListInfo(UnkStruct_020c0b30 *n, void (*cb)(u32, u32, void *), void *arg) {
    for (; n != 0; n = n->next) {
        cb(n->a, n->b, arg);
    }
}

#pragma thumb reset
