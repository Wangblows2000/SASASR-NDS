#include <nitro/types.h>

#pragma thumb on

void func_020d0b08(void *ctx, u32 poly);
u8 func_020d0c0c(void *ctx, const void *data, u32 len);
void func_020d05a4(void *ctx);
void func_020d05cc(void *ctx, const void *data, u32 len);
void func_020d0660(void *ctx, void *digest);

u64 func_02074f18(u32 id, u32 key, s32 mode) {
    u8 crc[0x100];
    u8 md5[0x58];
    u8 digest[0x10];
    u32 in[2];
    u32 h;
    in[0] = id;
    in[1] = key;
    switch (mode) {
    case 0:
        func_020d0b08(crc, 7);
        h = func_020d0c0c(crc, in, 8) & 0x7f;
        break;
    case 1:
    default:
        func_020d05a4(md5);
        func_020d05cc(md5, in, 8);
        func_020d0660(md5, digest);
        h = (digest[0] >> 1) & 0x7f;
        break;
    }
    return ((u64)h << 32) | id;
}

#pragma thumb reset
