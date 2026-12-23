#include <nitro/types.h>
#include "libs/NitroWiFi/ssl/ssl_sha1.h"

#pragma thumb on
u32 R_sha1(s32 i, u32 *w) {
    u32 t = w[(i + 13) & 15] ^ w[i ^ 8] ^ w[(i + 2) & 15] ^ w[i];
    return w[i] = (t << 1) | (t >> 31);
}
#pragma thumb reset
