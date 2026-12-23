#include <nitro/types.h>
#pragma thumb on
void G2x_SetBlendAlpha_(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    *p = (0x40 | a | (b << 8)) | (((d << 8) | c) << 16);
}
#pragma thumb reset
