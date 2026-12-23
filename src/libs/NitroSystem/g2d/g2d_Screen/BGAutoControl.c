#include <nitro/types.h>

#pragma thumb on

void BGAutoControlText(s32 bg, u32 color, s32 w, s32 h, u32 scrBase, u32 chrBase);
void BGAutoControlAffine(s32 bg, s32 w, s32 h, u32 scrBase, u32 chrBase);
void BGAutoControl256x16Pltt(s32 bg, s32 w, s32 h, u32 scrBase, u32 chrBase);

void BGAutoControl(s32 bg, s32 type, u32 color, s32 w, s32 h, u32 scrBase, u32 chrBase) {
    switch (type) {
    case 0:
        BGAutoControlText(bg, color, w, h, scrBase, chrBase);
        break;
    case 1:
        BGAutoControlAffine(bg, w, h, scrBase, chrBase);
        break;
    case 2:
        BGAutoControl256x16Pltt(bg, w, h, scrBase, chrBase);
        break;
    }
}

#pragma thumb reset
