#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0200f9f8 {
    void *buf;
    void *obj;
} UnkStruct_0200f9f8;

extern UnkStruct_0200f9f8 data_02114630;
extern u32 data_021145c4;

void func_02038350(void *p);
s32 func_020051b0(u32 m, void *obj);

void func_0200f9f8(void) {
    if (data_02114630.obj != NULL) {
        func_02038350(data_02114630.buf);
        if (data_02114630.obj != NULL) {
            func_020051b0(data_021145c4, data_02114630.obj);
        }
        data_02114630.obj = NULL;
    }
}

#pragma thumb reset
