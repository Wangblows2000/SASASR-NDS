#include <nitro/types.h>

typedef struct { u32 w0, w1, w2; } UnkStruct_021296a0;
extern UnkStruct_021296a0 OSi_IrqCallbackInfo[];
extern UnkStruct_021296a0 data_021296a4[];
extern UnkStruct_021296a0 data_021296a8[];
u32 OS_EnableIrqMask(u32 mask);

#pragma thumb on

void OSi_EnterDmaCallback(u32 idx, u32 func, u32 arg) {
    u32 mask = 1 << (idx + 8);
    OSi_IrqCallbackInfo[idx].w0 = func;
    data_021296a8[idx].w0 = arg;
    data_021296a4[idx].w0 = OS_EnableIrqMask(mask) & mask;
}

#pragma thumb reset
