#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[8]; s32 key; } UnkStruct_020af8ec;

extern s32 data_0212170c;
s32 func_0209ae5c(s32);
UnkStruct_020af8ec *func_0209ae60(s32, s32);

UnkStruct_020af8ec *func_020af8ec(s32 key) {
    s32 i;
    UnkStruct_020af8ec *e;
    if (data_0212170c == 0) return NULL;
    for (i = 0; i < func_0209ae5c(data_0212170c); i++) {
        e = func_0209ae60(data_0212170c, i);
        if (e->key == key) return e;
    }
    return NULL;
}

#pragma thumb reset
