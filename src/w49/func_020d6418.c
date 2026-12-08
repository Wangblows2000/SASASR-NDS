#include <nitro/types.h>

typedef struct { u32 w0, w1, w2; } UnkStruct_021296a0;
extern UnkStruct_021296a0 data_021296a0[];
extern UnkStruct_021296a0 data_021296a4[];
extern UnkStruct_021296a0 data_021296a8[];
u32 func_020d649c(u32 mask);

#pragma thumb on

void func_020d6418(u32 idx, u32 func, u32 arg) {
    u32 mask = 1 << (idx + 8);
    data_021296a0[idx].w0 = func;
    data_021296a8[idx].w0 = arg;
    data_021296a4[idx].w0 = func_020d649c(mask) & mask;
}

#pragma thumb reset
