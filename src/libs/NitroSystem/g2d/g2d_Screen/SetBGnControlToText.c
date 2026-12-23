#include <nitro/types.h>

#pragma thumb on

typedef struct UnkEnt_020fe290 {
    u32 unk0;
    u32 unk4;
} UnkEnt_020fe290;

extern UnkEnt_020fe290 kBGModeTableText_g2d_Screen[];
extern vu16 *kBGnCntAddr_g2di_BGManipulator[];
void ChangeBGModeByTableMain(const UnkEnt_020fe290 *e);
void ChangeBGModeByTableSub(const UnkEnt_020fe290 *e);
u32 GX_GetBankForBGExtPltt(void);

void SetBGnControlToText(s32 bg, u32 size, u32 color, u32 scrBase, u32 chrBase) {
    vu16 *reg;
    u32 sub = bg & 3;
    BOOL ext = FALSE;
    if (bg <= 3) {
        u32 mode = GX_GetBankForBGExtPltt();
        if (mode != 0x20 && mode != 0x10 && mode != 0x60) {
            ext = TRUE;
        }
        ChangeBGModeByTableMain(&kBGModeTableText_g2d_Screen[sub]);
    } else {
        ChangeBGModeByTableSub(&kBGModeTableText_g2d_Screen[sub]);
    }
    reg = kBGnCntAddr_g2di_BGManipulator[bg];
    *reg = (u16)((size << 14) | (scrBase << 8) | (chrBase << 2) | (ext << 13) | (color << 7)) | (*reg & 0x43);
}

#pragma thumb reset
