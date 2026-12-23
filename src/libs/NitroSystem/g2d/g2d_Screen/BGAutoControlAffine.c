#include <nitro/types.h>

#pragma thumb on

typedef struct UnkEnt_020c31a0 {
    u16 w;
    u16 h;
    u16 size;
} UnkEnt_020c31a0;

extern const UnkEnt_020c31a0 kBGSizesAffine_g2d_Screen[];
extern u32 sBGAreaOver_g2d_Screen;
const UnkEnt_020c31a0 *SelectBGSize(const UnkEnt_020c31a0 *tab, s32 w, s32 h);
void SetBGnControlToAffine(s32 bg, u32 size, u32 area, u32 scrBase, u32 chrBase);

void BGAutoControlAffine(s32 bg, s32 w, s32 h, u32 scrBase, u32 chrBase) {
    SetBGnControlToAffine(bg, SelectBGSize(kBGSizesAffine_g2d_Screen, w, h)->size, sBGAreaOver_g2d_Screen, scrBase, chrBase);
}

#pragma thumb reset
