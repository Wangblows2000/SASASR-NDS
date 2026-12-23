#include <nitro/types.h>

#pragma thumb on

typedef struct UnkHdr_020c3a40 {
    u16 w;
    u16 h;
    u16 color;
    u16 type;
} UnkHdr_020c3a40;

void BGAutoControl(s32 bg, s32 type, u32 color, s32 w, s32 h, u32 scrBase, u32 chrBase);
void NNS_G2dBGLoadElementsEx(s32 bg, const void *scr, const void *chr, const u32 *cfg, const void *pos, u32 p5);

void NNS_G2dBGSetup(s32 bg, const UnkHdr_020c3a40 *hdr, const void *chr, const u32 *cfg, const void *pos, u32 p5, u32 scrBase, u32 chrBase) {
    BOOL color = FALSE;
    if (hdr->color != 0) {
        color = TRUE;
    }
    BGAutoControl(bg, hdr->type, color, hdr->w, hdr->h, scrBase, chrBase);
    NNS_G2dBGLoadElementsEx(bg, hdr, chr, cfg, pos, p5);
}

#pragma thumb reset
