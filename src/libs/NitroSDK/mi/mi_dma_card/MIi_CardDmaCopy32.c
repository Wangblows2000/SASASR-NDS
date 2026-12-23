#include <nitro/types.h>

#pragma thumb on

void MIi_DmaSetParameters(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void MIi_CheckAnotherAutoDMA(u32 ch, u32 mode);
void MIi_CheckDma0SourceAddress(u32 ch, u32 src, u32 size, u32 mode);

void MIi_CardDmaCopy32(u32 ch, u32 src, u32 dest, u32 size) {
    MIi_CheckAnotherAutoDMA(ch, 0xffffffff);
    MIi_CheckDma0SourceAddress(ch, src, size, 0x01000000);
    if (size != 0) {
        vu32 *reg = (vu32 *)(0x040000b0 + (ch * 3 + 2) * 4);
        while (*reg & 0x80000000) {
        }
        MIi_DmaSetParameters(ch, src, dest, 0xaf000001, 0);
    }
}

#pragma thumb reset
