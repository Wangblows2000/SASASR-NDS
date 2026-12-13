#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0209ae60 {
    s32 count;
    s32 cap;
    s32 stride;
    s32 grow;
    void (*cb)(void *);
    u8 *data;
} UnkStruct_0209ae60;

void *func_0209c68c(void *p, s32 size);

void func_0209adc4(UnkStruct_0209ae60 *p) {
    p->cap += p->grow;
    p->data = func_0209c68c(p->data, p->cap * p->stride);
}

#pragma thumb reset
