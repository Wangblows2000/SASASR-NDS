#include <nitro/types.h>

#pragma thumb on
u32 func_020bf114(s32 i, u32 *w) {
    u32 t = w[(i + 13) & 15] ^ w[i ^ 8] ^ w[(i + 2) & 15] ^ w[i];
    return w[i] = (t << 1) | (t >> 31);
}
#pragma thumb reset
