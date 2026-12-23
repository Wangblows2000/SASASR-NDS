#include <nitro/types.h>
#pragma thumb on
typedef struct UnkCanvas_020c4d18 { u8 *buf; s32 w; s32 h; u8 bpp; } UnkCanvas_020c4d18;
void MIi_CpuClearFast(u32 data, void *dst, u32 size);
void ClearContinuous(const UnkCanvas_020c4d18 *cv, u32 c) {
    if (cv->bpp == 4) { c = c | (c << 4); c = c | (c << 8); c = c | (c << 16); } else { c = c | (c << 8); c = c | (c << 16); }
MIi_CpuClearFast(c, cv->buf, cv->w * cv->h * ((s32)(cv->bpp * 8 * 8) / 8));
}
#pragma thumb reset
