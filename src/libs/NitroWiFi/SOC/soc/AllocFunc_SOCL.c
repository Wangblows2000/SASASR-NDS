#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xc];
    u32 *(*alloc)(u32 a, u32 size);
} UnkStruct_020b8ce4;

extern UnkStruct_020b8ce4 data_02121c4c;

void *AllocFunc_SOCL(u32 size) {
    u32 n = size + 4;
    u32 *p = data_02121c4c.alloc(0, n);
    if (p != 0) {
        *p = n;
        p++;
    }
    return p;
}

#pragma thumb reset
