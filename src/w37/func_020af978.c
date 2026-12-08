#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 list; } UnkStruct_020af978_g;

extern UnkStruct_020af978_g data_0212170c;
s32 func_0209ae5c(s32);
void *func_0209ae60(s32, s32);
void func_0209af08(s32, s32);

void func_020af978(void *p) {
    s32 i;
    for (i = 0; i < func_0209ae5c(data_0212170c.list); i++) {
        if (p == func_0209ae60(data_0212170c.list, i)) {
            func_0209af08(data_0212170c.list, i);
            return;
        }
    }
}

#pragma thumb reset
