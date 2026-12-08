#include <nitro/types.h>

typedef struct { u32 w0, w1, w2; } UnkStruct_021296d0;
extern UnkStruct_021296d0 data_021296d0[];
extern UnkStruct_021296d0 data_021296d4[];
extern UnkStruct_021296d0 data_021296d8[];
u32 func_020d649c(u32 mask);

#pragma thumb on

void func_020d644c(u32 idx, u32 func, u32 arg) {
    data_021296d0[idx].w0 = func;
    data_021296d8[idx].w0 = arg;
    func_020d649c(1 << (idx + 3));
    data_021296d4[idx].w0 = 1;
}

#pragma thumb reset
