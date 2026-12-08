#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x44];
    u32 mul;
    u32 add;
    u32 mod;
} UnkStruct_0210e9e4;
extern UnkStruct_0210e9e4 data_0210e9e4;
extern s32 data_02120408;

u8 func_0208e45c(void) {
    data_02120408 = (data_0210e9e4.add + data_0210e9e4.mul * data_02120408) % data_0210e9e4.mod;
    return data_02120408 >> 16;
}

#pragma thumb reset
