#include <nitro/types.h>

#pragma thumb on
void long_from_char_sha1(u32 *out, const u8 *in, u32 len) {
    u32 i;
    for (i = 0; i < len; i += 4)
        *out++ = (in[i] << 24) | (in[i + 1] << 16) | (in[i + 2] << 8) | in[i + 3];
}
#pragma thumb reset
