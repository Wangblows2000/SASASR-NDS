#include <nitro/types.h>

#pragma thumb on

typedef struct UnkEnt_020c31a0 {
    u16 w;
    u16 h;
    u16 size;
} UnkEnt_020c31a0;

extern const UnkEnt_020c31a0 kBGSizesText_g2d_Screen[];
const UnkEnt_020c31a0 *SelectBGSize(const UnkEnt_020c31a0 *tab, s32 w, s32 h);
void SetBGnControlToText(s32 bg, u32 size, u32 color, u32 scrBase, u32 chrBase);

void BGAutoControlText(s32 bg, u32 color, s32 w, s32 h, u32 scrBase, u32 chrBase) {
    SetBGnControlToText(bg, SelectBGSize(kBGSizesText_g2d_Screen, w, h)->size, color, scrBase, chrBase);
}

#pragma thumb reset
