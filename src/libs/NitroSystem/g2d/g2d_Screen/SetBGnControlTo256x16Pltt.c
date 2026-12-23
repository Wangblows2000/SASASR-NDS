#include <nitro/types.h>

#pragma thumb on

typedef struct UnkEnt_020fe218 {
    u32 unk0;
    u32 unk4;
} UnkEnt_020fe218;

extern UnkEnt_020fe218 kBGModeTable256x16Pltt_g2d_Screen[];
extern vu16 *kBGnCntAddr_g2di_BGManipulator[];
void ChangeBGModeByTableMain(const UnkEnt_020fe218 *e);
void ChangeBGModeByTableSub(const UnkEnt_020fe218 *e);

void SetBGnControlTo256x16Pltt(s32 bg, u32 size, u32 area, u32 scrBase, u32 chrBase) {
    vu16 *reg;
    if (bg <= 3) {
        ChangeBGModeByTableMain(&kBGModeTable256x16Pltt_g2d_Screen[bg - 2]);
    } else {
        ChangeBGModeByTableSub(&kBGModeTable256x16Pltt_g2d_Screen[bg - 6]);
    }
    reg = kBGnCntAddr_g2di_BGManipulator[bg];
    *reg = (u16)((size << 14) | (scrBase << 8) | (chrBase << 2) | (area << 13)) | (*reg & 0x43);
}

#pragma thumb reset
