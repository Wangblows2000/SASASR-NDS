#include <nitro/types.h>

#pragma thumb on

void LoadScreenPltt(s32 bg, const u32 *p, const void *h, u32 p3);
void LoadBGCharacter(s32 bg, const void *chr, const void *pos);
void LoadBGScreen(s32 bg, const void *scr);

void NNS_G2dBGLoadElementsEx(s32 bg, const void *scr, const void *chr, const u32 *cfg, const void *pos, u32 p5) {
    if (cfg != 0 && scr != 0) {
        LoadScreenPltt(bg, cfg, scr, p5);
    }
    if (chr != 0) {
        LoadBGCharacter(bg, chr, pos);
    }
    if (scr != 0) {
        LoadBGScreen(bg, scr);
    }
}

#pragma thumb reset
