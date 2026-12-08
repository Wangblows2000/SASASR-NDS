#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_021151c8 {
    void *f0;
    u32 f4;
    void *f8;
} UnkStruct_021151c8;

extern UnkStruct_021151c8 data_021151c8;
extern void *data_021145c4;
void func_020051b0(void *p, void *q);
void func_02038350(void *p);

void func_0203c5dc(void) {
    if (data_021151c8.f0 != NULL) {
        func_020051b0(data_021145c4, data_021151c8.f0);
    }
    if (data_021151c8.f8 != NULL) {
        func_02038350(data_021151c8.f8);
        data_021151c8.f8 = NULL;
    }
}

#pragma thumb reset
