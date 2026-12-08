#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *(*f4)(void *a, void *b, u32 c);
} UnkStruct_0211dd50;

extern UnkStruct_0211dd50 data_0211dd50;

void *func_02075898(void *p, void *q);

void *func_020758cc(void *a, u8 *b, u32 c) {
    void *r = data_0211dd50.f4(a, b + 0x20, c);
    if (r == NULL) {
        return NULL;
    }
    return func_02075898(r, b);
}

#pragma thumb reset
