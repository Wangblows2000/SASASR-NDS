#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[4]; } Bytes_020b3b0c;

void func_020b3b0c(u8 **dst, Bytes_020b3b0c v, u32 *cnt) {
    u8 *d = *dst; const u8 *s = (const u8 *)&v; d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
    *cnt += 4;
    *dst += 4;
}

#pragma thumb reset
