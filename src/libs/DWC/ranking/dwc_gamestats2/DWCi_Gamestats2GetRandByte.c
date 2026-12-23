#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x44];
    u32 mul;
    u32 add;
    u32 mod;
} UnkStruct_0210e9e4;
extern UnkStruct_0210e9e4 sWork_dwc_gamestats2;
extern s32 sRandValue_dwc_gamestats2;

u8 DWCi_Gamestats2GetRandByte(void) {
    sRandValue_dwc_gamestats2 = (sWork_dwc_gamestats2.add + sWork_dwc_gamestats2.mul * sRandValue_dwc_gamestats2) % sWork_dwc_gamestats2.mod;
    return sRandValue_dwc_gamestats2 >> 16;
}

#pragma thumb reset
